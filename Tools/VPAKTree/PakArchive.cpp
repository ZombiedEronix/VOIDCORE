#include "PakArchive.hpp"
#include "PathUtils.hpp"
#include "VPAK.hpp"

#include <fstream>
#include <cstring>
#include <string_view>

namespace VPAKTREE
{
    bool PakArchive::Load(const std::string &path, std::string &outError)
    {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open())
        {
            outError = "Failed to open " + path;
            return false;
        }

        VoidCore::VPAK::Header header{};
        file.read(reinterpret_cast<char *>(&header), sizeof(VoidCore::VPAK::Header));

        if (!file || std::memcmp(header.magic, "VPAK", 4) != 0 || header.version != 2)
        {
            outError = "Invalid VPAK signature or unsupported version (expected v2)";
            return false;
        }

        m_pakPath = path;
        m_version = header.version;
        m_priority = header.priority;
        m_totalOrig = 0;
        m_totalComp = 0;
        m_dependencies.clear();
        m_files.clear();

        for (uint32_t i = 0; i < header.dependencyCount; ++i)
        {
            uint16_t len = 0;
            file.read(reinterpret_cast<char *>(&len), sizeof(len));
            std::string dep(len, '\0');
            if (len > 0)
                file.read(dep.data(), len);
            m_dependencies.push_back(std::move(dep));
        }

        file.seekg(static_cast<std::streamoff>(header.tocOffset), std::ios::beg);
        std::vector<VoidCore::VPAK::Entry> entries(header.fileCount);
        if (header.fileCount > 0)
            file.read(reinterpret_cast<char *>(entries.data()), header.fileCount * sizeof(VoidCore::VPAK::Entry));

        std::string stringTable;
        if (header.stringTableSize > 0)
        {
            stringTable.resize(header.stringTableSize);
            file.seekg(static_cast<std::streamoff>(header.stringTableOffset), std::ios::beg);
            file.read(stringTable.data(), static_cast<std::streamsize>(header.stringTableSize));
        }

        m_files.reserve(entries.size());
        for (const auto &e : entries)
        {
            m_totalOrig += e.originalSize;
            m_totalComp += e.compressedSize;

            std::string entryPath = "<stripped>";
            if (e.nameLength > 0 && static_cast<uint64_t>(e.nameOffset) + e.nameLength <= stringTable.size())
                entryPath.assign(stringTable.data() + e.nameOffset, e.nameLength);

            entryPath = PathUtils::NormalizeDir(entryPath);
            m_files.push_back({std::move(entryPath),
                               e.pathHash,
                               e.dataOffset,
                               e.originalSize,
                               e.compressedSize,
                               e.compressionType == static_cast<uint8_t>(VoidCore::VPAK::CompressionType::LZ4)});
        }

        return true;
    }

    bool PakArchive::DirExists(const std::string &targetDir) const
    {
        if (targetDir.empty())
            return true;

        std::string prefix = targetDir + "/";
        for (const auto &f : m_files)
        {
            if (f.fullPath.compare(0, prefix.size(), prefix) == 0)
                return true;
        }
        return false;
    }

    DirListing PakArchive::ListDirectory(const std::string &cwd) const
    {
        DirListing result;
        std::string prefix = cwd.empty() ? "" : cwd + "/";

        for (const auto &f : m_files)
        {
            if (!prefix.empty() && f.fullPath.compare(0, prefix.size(), prefix) != 0)
                continue;

            std::string_view rest(f.fullPath.data() + prefix.size(), f.fullPath.size() - prefix.size());
            size_t slashPos = rest.find('/');
            if (slashPos != std::string_view::npos)
                result.subdirs.emplace(rest.substr(0, slashPos));
            else
                result.files.push_back(&f);
        }

        return result;
    }

    std::vector<const FileRecord *> PakArchive::FindFiles(const std::string &query) const
    {
        std::vector<const FileRecord *> matches;
        for (const auto &f : m_files)
        {
            if (f.fullPath.find(query) != std::string::npos)
                matches.push_back(&f);
        }
        return matches;
    }
}
