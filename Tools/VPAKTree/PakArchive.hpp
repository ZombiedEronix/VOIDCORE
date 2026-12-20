#pragma once

#include <string>
#include <vector>
#include <set>
#include <cstdint>

namespace VPAKTREE
{
    struct FileRecord
    {
        std::string fullPath;
        uint64_t hash;
        uint64_t offset;
        uint32_t origSize;
        uint32_t compSize;
        bool lz4;
    };

    struct DirListing
    {
        std::set<std::string> subdirs;
        std::vector<const FileRecord *> files;
    };

    class PakArchive
    {
    public:
        bool Load(const std::string &path, std::string &outError);

        bool DirExists(const std::string &targetDir) const;
        DirListing ListDirectory(const std::string &cwd) const;
        std::vector<const FileRecord *> FindFiles(const std::string &query) const;

        const std::string &GetPath() const { return m_pakPath; }
        uint32_t GetVersion() const { return m_version; }
        int32_t GetPriority() const { return m_priority; }
        uint32_t GetFileCount() const { return static_cast<uint32_t>(m_files.size()); }
        uint64_t GetTotalOrigSize() const { return m_totalOrig; }
        uint64_t GetTotalCompSize() const { return m_totalComp; }
        const std::vector<std::string> &GetDependencies() const { return m_dependencies; }

    private:
        std::string m_pakPath;
        uint32_t m_version = 0;
        int32_t m_priority = 0;
        uint64_t m_totalOrig = 0;
        uint64_t m_totalComp = 0;

        std::vector<std::string> m_dependencies;
        std::vector<FileRecord> m_files;
    };
}
