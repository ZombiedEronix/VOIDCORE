#pragma once
#include <cstdint>

namespace VoidCore::VCMT
{
    enum class Topology : uint8_t
    {
        TriangleList = 0,
        TriangleStrip = 1,
        LineList = 2,
        PointList = 3
    };

    enum class CullMode : uint8_t
    {
        Back = 0,
        Front = 1,
        None = 2
    };

    enum class FrontFace : uint8_t
    {
        CounterClockwise = 0,
        Clockwise = 1
    };

    enum class CompareOp : uint8_t
    {
        Less = 0,
        LessEqual = 1
    };

    enum class BlendFactor : uint8_t
    {
        Zero = 0,
        One = 1,
        SrcColor = 2,
        OneMinusSrcColor = 3,
        DstColor = 4,
        OneMinusDstColor = 5,
        SrcAlpha = 6,
        OneMinusSrcAlpha = 7,
        DstAlpha = 8,
        OneMinusDstAlpha = 9
    };

    enum class BlendOp : uint8_t
    {
        Add = 0,
        Subtract = 1,
        ReverseSubtract = 2,
        Min = 3,
        Max = 4
    };

#pragma pack(push, 1)
    struct BlendState
    {
        uint8_t enable = 0;
        BlendFactor srcColor = BlendFactor::One;
        BlendFactor dstColor = BlendFactor::Zero;
        BlendOp colorOp = BlendOp::Add;
        BlendFactor srcAlpha = BlendFactor::One;
        BlendFactor dstAlpha = BlendFactor::Zero;
        BlendOp alphaOp = BlendOp::Add;
    };

    struct Header
    {
        char magic[4] = {'V', 'C', 'M', 'T'};
        uint32_t version = 1;

        Topology topology = Topology::TriangleList;
        CullMode cullMode = CullMode::Back;
        FrontFace frontFace = FrontFace::CounterClockwise;

        uint8_t depthTestEnable = 1;
        uint8_t depthWriteEnable = 1;
        CompareOp depthCompareOp = CompareOp::Less;

        uint8_t blendCount = 0;
        uint8_t reserved = 0;

        uint16_t shaderPathLength = 0;
        uint16_t textureCount = 0;
        uint16_t floatCount = 0;
        uint16_t vectorCount = 0;
    };

    struct TextureEntry
    {
        uint32_t slot = 0;
        uint8_t srgb = 0;
        uint16_t pathLength = 0;
    };

    struct FloatEntry
    {
        uint16_t nameLength = 0;
        float value = 0.0f;
    };

    struct VectorEntry
    {
        uint16_t nameLength = 0;
        float value[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    };
#pragma pack(pop)
}
