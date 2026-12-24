#pragma once
#include <vector>
#include <cstdint>
namespace VoidPacker::SPIRV
{
    class Builder
    {
    public:
        static std::vector<uint8_t> BuildVCSPBinary(const std::vector<uint32_t> &vsSpirv, const std::vector<uint32_t> &fsSpirv);
    };
}