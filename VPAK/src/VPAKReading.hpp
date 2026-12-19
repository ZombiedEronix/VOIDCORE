#pragma once

#include "VPAK.hpp"
#include <cstdint>
#include <fstream>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace VoidCore::VPAK
{
    struct ArchiveFileInfo
    {
        std::string path;
        uint32_t compressedSize = 0;
        uint32_t originalSize = 0;
        uint32_t archiveIndex = 0;
        CompressionType compression = CompressionType::None;
    };

    class AssetPakReader
    {
    public:
        AssetPakReader() = default;
        ~AssetPakReader() = default;

        AssetPakReader(const AssetPakReader &) = delete;
        AssetPakReader &operator=(const AssetPakReader &) = delete;

        bool Mount(const std::string &pakPath, bool autoMountDependencies = true);
        void UnmountAll();

        bool Exists(std::string_view assetPath) const;
        bool ReadFile(std::string_view assetPath, std::vector<uint8_t> &outData);
        bool ReadTextFile(std::string_view assetPath, std::string &outText);

        std::vector<ArchiveFileInfo> ListAllFiles() const;
        std::vector<ArchiveFileInfo> ListDirectory(std::string_view directoryPath, bool recursive = false) const;
        std::vector<std::string> ListSubdirectories(std::string_view directoryPath) const;

    private:
        struct MountedArchive
        {
            std::string filePath;
            std::ifstream stream;
            Header header{};
            std::vector<Entry> entries;
            std::string stringTable;
            std::vector<std::string> dependencies;
        };

        struct ResolvedEntry
        {
            uint32_t archiveIndex = 0;
            uint32_t entryIndex = 0;
            uint32_t priority = 0;
        };

        bool MountSingle(const std::string &pakPath, std::vector<std::string> &outDependencies);
        void RebuildLookupTable();
        static std::string NormalizePathString(std::string_view path);

    private:
        std::vector<std::unique_ptr<MountedArchive>> m_Archives;
        std::unordered_map<uint64_t, ResolvedEntry> m_Lookup;
    };
}
