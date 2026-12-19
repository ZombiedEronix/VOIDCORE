#pragma once

#include "VPAK.hpp"
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace VoidCore::VPAK
{
    class AssetPakWriter
    {
    public:
        void SetPriority(uint32_t priority) { m_Priority = priority; }
        void AddDependency(std::string_view relativePakPath);

        bool AddFileFromDisk(std::string_view archivePath, const std::string &diskPath, bool compress = true);
        void AddFileFromMemory(std::string_view archivePath, const std::vector<uint8_t> &data, bool compress = true);

        bool Build(const std::string &outputPakPath);

    private:
        struct PendingFile
        {
            std::string normalizedPath;
            uint64_t pathHash = 0;
            std::vector<uint8_t> data;
            uint32_t originalSize = 0;
            CompressionType compression = CompressionType::None;
        };

        static std::string NormalizeArchivePath(std::string_view path);

    private:
        uint32_t m_Priority = 0;
        std::vector<std::string> m_Dependencies;
        std::vector<PendingFile> m_Files;
    };
}
