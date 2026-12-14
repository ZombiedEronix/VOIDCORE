#pragma once
#include <cstdint>
#include <spirv-reflect/include/spirv/unified1/spirv.h>
#include "Device/RHITypes.hpp"

namespace VoidCore::RHI::ReflectUtils
{
    inline Format SpvFormatToRHI(SpvReflectFormat fmt)
    {
        switch (fmt)
        {
        case SPV_REFLECT_FORMAT_R32_SFLOAT:
            return Format::R32_FLOAT;
        case SPV_REFLECT_FORMAT_R32G32_SFLOAT:
            return Format::RG32_FLOAT;
        case SPV_REFLECT_FORMAT_R32G32B32_SFLOAT:
            return Format::RGB32_FLOAT;
        case SPV_REFLECT_FORMAT_R32G32B32A32_SFLOAT:
            return Format::RGBA32_FLOAT;

        case SPV_REFLECT_FORMAT_R32_UINT:
            return Format::R32_UINT;

        case SPV_REFLECT_FORMAT_R16_SFLOAT:
            return Format::R16_FLOAT;
        case SPV_REFLECT_FORMAT_R16G16_SFLOAT:
            return Format::RG16_FLOAT;
        case SPV_REFLECT_FORMAT_R16G16B16A16_SFLOAT:
            return Format::RGBA16_FLOAT;

        // case SPV_REFLECT_FORMAT_R8_UNORM:
        //     return Format::R8_UNORM;
        // case SPV_REFLECT_FORMAT_R8G8_UNORM:
        //     return Format::RG8_UNORM;
        // case SPV_REFLECT_FORMAT_R8G8B8A8_UNORM:
        //     return Format::RGBA8_UNORM;
        // case SPV_REFLECT_FORMAT_B8G8R8A8_UNORM:
        //     return Format::BGRA8_UNORM;

        default:
            return Format::Unknown;
        }
    }

    inline uint32_t GetFormatStride(Format fmt)
    {
        switch (fmt)
        {
        case Format::R8_UNORM:
            return 1;

        case Format::RG8_UNORM:
        case Format::R16_FLOAT:
            return 2;

        case Format::RGBA8_UNORM:
        case Format::RGBA8_SRGB:
        case Format::BGRA8_UNORM:
        case Format::RG16_FLOAT:
        case Format::R32_FLOAT:
        case Format::R32_UINT:
        case Format::D32_FLOAT:
        case Format::D24_UNORM_S8_UINT:
            return 4;

        case Format::RGBA16_FLOAT:
        case Format::RG32_FLOAT:
            return 8;

        case Format::RGB32_FLOAT:
            return 12;

        case Format::RGBA32_FLOAT:
            return 16;

        default:
            return 0;
        }
    }
}
