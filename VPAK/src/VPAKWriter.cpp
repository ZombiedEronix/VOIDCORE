#include "VPAKWriter.hpp"
#include <algorithm>
#include <fstream>
#include <lz4.h>

namespace VoidCore::VPAK
{
    std::string AssetPakWriter::NormalizeArchivePath(std::string_view path)
    {
        path = NormalizeAssetPathView(path);
        std::string result(path);
        std::replace(result.begin(), result.end(), '\\', '/');
        while (!result.empty() && result.back() == '/')
            result.pop_back();
        return result;
    }

    void AssetPakWriter::AddDependency(std::string_view relativePakPath)
    {
        std::string dep(relativePakPath);
        std::replace(dep.begin(), dep.end(), '\\', '/');
        m_Dependencies.push_back(std::move(dep));
    }

    bool AssetPakWriter::AddFileFromDisk(std::string_view archivePath, const std::string &diskPath, bool compress)
    {
        std::ifstream file(diskPath, std::ios::binary | std::ios::ate);
        if (!file.is_open())
            return false;

        std::streamsize size = file.tellg();
        if (size < 0)
            return false;

        file.seekg(0, std::ios::beg);
        std::vector<uint8_t> buffer(static_cast<size_t>(size));
        if (size > 0 && !file.read(reinterpret_cast<char *>(buffer.data()), size))
            return false;

        AddFileFromMemory(archivePath, buffer, compress);
        return true;
    }

    void AssetPakWriter::AddFileFromMemory(std::string_view archivePath, const std::vector<uint8_t> &data, bool compress)
    {
        std::string normPath = NormalizeArchivePath(archivePath);
        uint64_t hash = HashAssetPath(normPath);

        PendingFile pending;
        pending.normalizedPath = std::move(normPath);
        pending.pathHash = hash;
        pending.originalSize = static_cast<uint32_t>(data.size());

        if (compress && !data.empty())
        {
            int maxDstSize = LZ4_compressBound(static_cast<int>(data.size()));
            std::vector<uint8_t> compressed(static_cast<size_t>(maxDstSize));

            int compressedBytes = LZ4_compress_default(
                reinterpret_cast<const char *>(data.data()),
                reinterpret_cast<char *>(compressed.data()),
                static_cast<int>(data.size()),
                maxDstSize);

            if (compressedBytes > 0 && static_cast<size_t>(compressedBytes) < data.size())
            {
                compressed.resize(static_cast<size_t>(compressedBytes));
                pending.data = std::move(compressed);
                pending.compression = CompressionType::LZ4;
            }
            else
            {
                pending.data = data;
                pending.compression = CompressionType::None;
            }
        }
        else
        {
            pending.data = data;
            pending.compression = CompressionType::None;
        }

        auto it = std::find_if(m_Files.begin(), m_Files.end(), [hash](const PendingFile &f)
                               { return f.pathHash == hash; });
        if (it != m_Files.end())
            *it = std::move(pending);
        else
            m_Files.push_back(std::move(pending));
    }

    bool AssetPakWriter::Build(const std::string &outputPakPath)
    {
        std::ofstream out(outputPakPath, std::ios::binary);
        if (!out.is_open())
            return false;

        std::sort(m_Files.begin(), m_Files.end(), [](const PendingFile &a, const PendingFile &b)
                  { return a.pathHash < b.pathHash; });

        Header header{};
        header.version = 2;
        header.priority = m_Priority;
        header.fileCount = static_cast<uint32_t>(m_Files.size());
        header.dependencyCount = static_cast<uint32_t>(m_Dependencies.size());

        out.write(reinterpret_cast<const char *>(&header), sizeof(Header));

        for (const auto &dep : m_Dependencies)
        {
            uint16_t len = static_cast<uint16_t>(dep.size());
            out.write(reinterpret_cast<const char *>(&len), sizeof(uint16_t));
            if (len > 0)
                out.write(dep.data(), len);
        }

        std::vector<Entry> entries;
        entries.reserve(m_Files.size());

        std::string stringTable;

        for (const auto &file : m_Files)
        {
            Entry entry{};
            entry.pathHash = file.pathHash;
            entry.dataOffset = static_cast<uint64_t>(out.tellp());
            entry.compressedSize = static_cast<uint32_t>(file.data.size());
            entry.originalSize = file.originalSize;
            entry.nameOffset = static_cast<uint32_t>(stringTable.size());
            entry.nameLength = static_cast<uint16_t>(file.normalizedPath.size());
            entry.compressionType = static_cast<uint8_t>(file.compression);
            entry.flags = 0;

            stringTable.append(file.normalizedPath);
            stringTable.push_back('\0');

            if (!file.data.empty())
                out.write(reinterpret_cast<const char *>(file.data.data()), static_cast<std::streamsize>(file.data.size()));

            entries.push_back(entry);
        }

        header.tocOffset = static_cast<uint64_t>(out.tellp());
        header.tocSize = static_cast<uint64_t>(entries.size() * sizeof(Entry));
        if (!entries.empty())
            out.write(reinterpret_cast<const char *>(entries.data()), static_cast<std::streamsize>(header.tocSize));

        header.stringTableOffset = static_cast<uint64_t>(out.tellp());
        header.stringTableSize = static_cast<uint64_t>(stringTable.size());
        if (!stringTable.empty())
            out.write(stringTable.data(), static_cast<std::streamsize>(header.stringTableSize));

        out.seekp(0, std::ios::beg);
        out.write(reinterpret_cast<const char *>(&header), sizeof(Header));

        return out.good();
    }
}
