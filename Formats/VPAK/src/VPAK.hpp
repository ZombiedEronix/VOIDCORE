#pragma once

#include <cstdint>
#include <string_view>

namespace VoidCore::VPAK
{
    enum class CompressionType : uint8_t
    {
        None = 0,
        LZ4 = 1
    };

    enum HeaderFlags : uint32_t
    {
        HeaderFlag_None = 0,
        HeaderFlag_CompressedTOC = 1 << 0
    };

#pragma pack(push, 1)
    struct Header
    {
        char magic[4] = {'V', 'P', 'A', 'K'};
        uint32_t version = 2;

        uint32_t flags = HeaderFlag_None;
        uint32_t priority = 0;

        uint32_t fileCount = 0;
        uint32_t dependencyCount = 0;

        uint64_t tocOffset = 0;
        uint64_t tocSize = 0;
        uint64_t stringTableOffset = 0;
        uint64_t stringTableSize = 0;
    };

    struct Entry
    {
        uint64_t pathHash = 0;
        uint64_t dataOffset = 0;
        uint32_t compressedSize = 0;
        uint32_t originalSize = 0;
        uint32_t nameOffset = 0;
        uint16_t nameLength = 0;
        uint8_t compressionType = static_cast<uint8_t>(CompressionType::None);
        uint8_t flags = 0;
    };
#pragma pack(pop)

    constexpr std::string_view NormalizeAssetPathView(std::string_view path)
    {
        if (path.starts_with("Assets/"))
            path.remove_prefix(7);
        else if (path.starts_with("Assets\\"))
            path.remove_prefix(7);

        while (!path.empty() && (path.front() == '/' || path.front() == '\\'))
            path.remove_prefix(1);

        return path;
    }

    constexpr uint64_t HashAssetPath(std::string_view path)
    {
        path = NormalizeAssetPathView(path);
        uint64_t hash = 14695981039346656037ULL;
        for (char c : path)
        {
            if (c == '\\')
                c = '/';
            hash ^= static_cast<uint8_t>(c);
            hash *= 1099511628211ULL;
        }
        return hash;
    }
}
