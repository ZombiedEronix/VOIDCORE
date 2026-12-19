#include "VPAKReading.hpp"
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <lz4.h>
#include <unordered_set>

namespace VoidCore::VPAK
{
    namespace fs = std::filesystem;

    std::string AssetPakReader::NormalizePathString(std::string_view path)
    {
        path = NormalizeAssetPathView(path);
        std::string result(path);
        std::replace(result.begin(), result.end(), '\\', '/');
        while (!result.empty() && result.back() == '/')
            result.pop_back();
        return result;
    }

    void AssetPakReader::UnmountAll()
    {
        m_Lookup.clear();
        m_Archives.clear();
    }

    bool AssetPakReader::Mount(const std::string &pakPath, bool autoMountDependencies)
    {
        std::unordered_set<std::string> visited;
        for (const auto &arch : m_Archives)
        {
            std::error_code ec;
            auto canonical = fs::weakly_canonical(arch->filePath, ec);
            visited.insert(ec ? arch->filePath : canonical.string());
        }

        std::vector<std::string> queue;
        queue.push_back(pakPath);

        bool mountedAny = false;

        while (!queue.empty())
        {
            std::string currentPath = std::move(queue.back());
            queue.pop_back();

            std::error_code ec;
            auto canonical = fs::weakly_canonical(currentPath, ec);
            std::string key = ec ? currentPath : canonical.string();

            if (visited.contains(key))
                continue;
            visited.insert(key);

            std::vector<std::string> deps;
            if (!MountSingle(currentPath, deps))
                continue;

            mountedAny = true;

            if (autoMountDependencies)
            {
                fs::path baseDir = fs::path(currentPath).parent_path();
                for (const auto &dep : deps)
                {
                    fs::path depPath = fs::path(dep);
                    if (depPath.is_relative())
                        depPath = baseDir / depPath;
                    queue.push_back(depPath.string());
                }
            }
        }

        if (mountedAny)
            RebuildLookupTable();

        return mountedAny;
    }

    bool AssetPakReader::MountSingle(const std::string &pakPath, std::vector<std::string> &outDependencies)
    {
        auto archive = std::make_unique<MountedArchive>();
        archive->filePath = pakPath;
        archive->stream.open(pakPath, std::ios::binary);
        if (!archive->stream.is_open())
            return false;

        archive->stream.read(reinterpret_cast<char *>(&archive->header), sizeof(Header));
        if (!archive->stream.good())
            return false;

        if (std::memcmp(archive->header.magic, "VPAK", 4) != 0 || archive->header.version != 2)
            return false;

        outDependencies.clear();
        for (uint32_t i = 0; i < archive->header.dependencyCount; ++i)
        {
            uint16_t len = 0;
            archive->stream.read(reinterpret_cast<char *>(&len), sizeof(uint16_t));
            if (!archive->stream.good())
                return false;

            std::string depName(len, '\0');
            if (len > 0)
            {
                archive->stream.read(depName.data(), len);
                if (!archive->stream.good())
                    return false;
            }
            archive->dependencies.push_back(depName);
            outDependencies.push_back(std::move(depName));
        }

        archive->stream.seekg(static_cast<std::streamoff>(archive->header.tocOffset), std::ios::beg);
        archive->entries.resize(archive->header.fileCount);
        if (archive->header.fileCount > 0)
        {
            archive->stream.read(
                reinterpret_cast<char *>(archive->entries.data()),
                static_cast<std::streamsize>(archive->header.fileCount * sizeof(Entry)));
            if (!archive->stream.good())
                return false;
        }

        if (archive->header.stringTableSize > 0)
        {
            archive->stream.seekg(static_cast<std::streamoff>(archive->header.stringTableOffset), std::ios::beg);
            archive->stringTable.resize(static_cast<size_t>(archive->header.stringTableSize));
            archive->stream.read(
                archive->stringTable.data(),
                static_cast<std::streamsize>(archive->header.stringTableSize));
            if (!archive->stream.good())
                return false;
        }

        m_Archives.push_back(std::move(archive));
        return true;
    }

    void AssetPakReader::RebuildLookupTable()
    {
        m_Lookup.clear();

        for (uint32_t archIdx = 0; archIdx < static_cast<uint32_t>(m_Archives.size()); ++archIdx)
        {
            const auto &arch = m_Archives[archIdx];
            uint32_t prio = arch->header.priority;

            for (uint32_t entryIdx = 0; entryIdx < static_cast<uint32_t>(arch->entries.size()); ++entryIdx)
            {
                const Entry &entry = arch->entries[entryIdx];
                auto it = m_Lookup.find(entry.pathHash);
                if (it == m_Lookup.end() || prio >= it->second.priority)
                {
                    m_Lookup[entry.pathHash] = ResolvedEntry{archIdx, entryIdx, prio};
                }
            }
        }
    }

    bool AssetPakReader::Exists(std::string_view assetPath) const
    {
        return m_Lookup.contains(HashAssetPath(assetPath));
    }

    bool AssetPakReader::ReadFile(std::string_view assetPath, std::vector<uint8_t> &outData)
    {
        uint64_t hash = HashAssetPath(assetPath);
        auto it = m_Lookup.find(hash);
        if (it == m_Lookup.end())
            return false;

        const ResolvedEntry &resolved = it->second;
        auto &archive = *m_Archives[resolved.archiveIndex];
        const Entry &entry = archive.entries[resolved.entryIndex];

        outData.resize(entry.originalSize);
        if (entry.originalSize == 0)
            return true;

        archive.stream.clear();
        archive.stream.seekg(static_cast<std::streamoff>(entry.dataOffset), std::ios::beg);

        auto compression = static_cast<CompressionType>(entry.compressionType);
        if (compression == CompressionType::LZ4)
        {
            std::vector<char> compressed(entry.compressedSize);
            archive.stream.read(compressed.data(), entry.compressedSize);
            if (!archive.stream.good())
                return false;

            int decompressedBytes = LZ4_decompress_safe(
                compressed.data(),
                reinterpret_cast<char *>(outData.data()),
                static_cast<int>(entry.compressedSize),
                static_cast<int>(entry.originalSize));

            return decompressedBytes == static_cast<int>(entry.originalSize);
        }
        else
        {
            archive.stream.read(reinterpret_cast<char *>(outData.data()), entry.originalSize);
            return archive.stream.good();
        }
    }

    bool AssetPakReader::ReadTextFile(std::string_view assetPath, std::string &outText)
    {
        std::vector<uint8_t> buffer;
        if (!ReadFile(assetPath, buffer))
            return false;

        outText.assign(reinterpret_cast<const char *>(buffer.data()), buffer.size());
        return true;
    }

    std::vector<ArchiveFileInfo> AssetPakReader::ListAllFiles() const
    {
        std::vector<ArchiveFileInfo> result;
        result.reserve(m_Lookup.size());

        for (const auto &[hash, resolved] : m_Lookup)
        {
            const auto &arch = *m_Archives[resolved.archiveIndex];
            const Entry &entry = arch.entries[resolved.entryIndex];

            std::string path;
            if (static_cast<size_t>(entry.nameOffset) + entry.nameLength <= arch.stringTable.size())
            {
                path.assign(arch.stringTable.data() + entry.nameOffset, entry.nameLength);
            }

            result.push_back(ArchiveFileInfo{
                std::move(path),
                entry.compressedSize,
                entry.originalSize,
                resolved.archiveIndex,
                static_cast<CompressionType>(entry.compressionType)});
        }

        std::sort(result.begin(), result.end(), [](const auto &a, const auto &b)
                  { return a.path < b.path; });

        return result;
    }

    std::vector<ArchiveFileInfo> AssetPakReader::ListDirectory(std::string_view directoryPath, bool recursive) const
    {
        std::string dir = NormalizePathString(directoryPath);
        std::string prefix = dir.empty() ? "" : (dir + "/");

        std::vector<ArchiveFileInfo> result;
        for (const auto &info : ListAllFiles())
        {
            if (!prefix.empty() && !info.path.starts_with(prefix))
                continue;

            std::string_view relative(info.path);
            relative.remove_prefix(prefix.size());

            if (!recursive && relative.find('/') != std::string_view::npos)
                continue;

            result.push_back(info);
        }
        return result;
    }

    std::vector<std::string> AssetPakReader::ListSubdirectories(std::string_view directoryPath) const
    {
        std::string dir = NormalizePathString(directoryPath);
        std::string prefix = dir.empty() ? "" : (dir + "/");

        std::unordered_set<std::string> uniqueDirs;
        for (const auto &info : ListAllFiles())
        {
            if (!prefix.empty() && !info.path.starts_with(prefix))
                continue;

            std::string_view relative(info.path);
            relative.remove_prefix(prefix.size());

            size_t slashPos = relative.find('/');
            if (slashPos != std::string_view::npos)
            {
                uniqueDirs.emplace(relative.substr(0, slashPos));
            }
        }

        std::vector<std::string> result(uniqueDirs.begin(), uniqueDirs.end());
        std::sort(result.begin(), result.end());
        return result;
    }
}
