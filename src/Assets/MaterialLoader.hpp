#pragma once

#include <cstring>
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>

#include "VCMT/VCMT.hpp"
#include "Entity/Material.hpp"
#include "Assets/File.hpp"
#include "Core/Debug.h"
#include "Device/RHITypes.hpp"
#include "Core/GarbageCollector/Ref.hpp"

class MaterialLoader
{
public:
    template <typename ShaderResolver, typename TextureResolver>
    static Ref<Material> LoadBinary(const VoidCore::Assets::File &asset, ShaderResolver &&getShader, TextureResolver &&getTexture)
    {
        const auto &str = asset.AsString();
        return LoadFromMemory(str.data(), str.size(), asset.GetPath(), std::forward<ShaderResolver>(getShader), std::forward<TextureResolver>(getTexture));
    }

    template <typename ShaderResolver, typename TextureResolver>
    static Ref<Material> LoadFromMemory(const void *data, size_t size, const std::string &debugPath, ShaderResolver &&getShader, TextureResolver &&getTexture)
    {
        if (!data || size < sizeof(VoidCore::VCMT::Header))
        {
            Debug::LogError("MaterialLoader: Invalid VCMAT size in " + debugPath);
            return nullptr;
        }

        const auto *ptr = static_cast<const uint8_t *>(data);
        const auto *end = ptr + size;

        VoidCore::VCMT::Header header{};
        std::memcpy(&header, ptr, sizeof(VoidCore::VCMT::Header));
        ptr += sizeof(VoidCore::VCMT::Header);

        if (std::memcmp(header.magic, "VCMT", 4) != 0 || header.version != 1)
        {
            Debug::LogError("MaterialLoader: Bad VCMAT magic or version in " + debugPath);
            return nullptr;
        }

        if (ptr + header.shaderPathLength > end)
            return nullptr;

        std::string shaderPath(reinterpret_cast<const char *>(ptr), header.shaderPathLength);
        ptr += header.shaderPathLength;

        Ref<const Shader> shader = getShader(shaderPath);
        if (!shader)
        {
            Debug::LogError("MaterialLoader: Failed to load shader -> " + shaderPath);
            return nullptr;
        }

        VoidCore::RHI::GraphicsPipelineDesc pipelineDesc;
        pipelineDesc.vertexShader = shader->GetVS();
        pipelineDesc.fragmentShader = shader->GetFS();
        pipelineDesc.vertexAttributes = shader->GetVertexAttributes();
        pipelineDesc.vertexBuffers = shader->GetVertexBufferLayout();

        pipelineDesc.topology = ToRHITopology(header.topology);
        pipelineDesc.rasterizer.cullMode = ToRHICullMode(header.cullMode);
        pipelineDesc.rasterizer.frontFace = ToRHIFrontFace(header.frontFace);
        pipelineDesc.depth.testEnable = header.depthTestEnable != 0;
        pipelineDesc.depth.writeEnable = header.depthWriteEnable != 0;
        pipelineDesc.depth.compareOp = ToRHICompareOp(header.depthCompareOp);

        if (ptr + sizeof(VoidCore::VCMT::BlendState) * header.blendCount > end)
            return nullptr;

        uint32_t slotCount = 0;
        for (uint8_t i = 0; i < header.blendCount; ++i)
        {
            VoidCore::VCMT::BlendState bs{};
            std::memcpy(&bs, ptr, sizeof(VoidCore::VCMT::BlendState));
            ptr += sizeof(VoidCore::VCMT::BlendState);

            if (slotCount < VoidCore::RHI::kMaxColorTargets)
            {
                pipelineDesc.blend[slotCount].enable = bs.enable != 0;
                pipelineDesc.blend[slotCount].srcColor = ToRHIBlendFactor(bs.srcColor);
                pipelineDesc.blend[slotCount].dstColor = ToRHIBlendFactor(bs.dstColor);
                pipelineDesc.blend[slotCount].colorOp = ToRHIBlendOp(bs.colorOp);
                pipelineDesc.blend[slotCount].srcAlpha = ToRHIBlendFactor(bs.srcAlpha);
                pipelineDesc.blend[slotCount].dstAlpha = ToRHIBlendFactor(bs.dstAlpha);
                pipelineDesc.blend[slotCount].alphaOp = ToRHIBlendOp(bs.alphaOp);
                slotCount++;
            }
        }
        if (slotCount > 0)
            pipelineDesc.colorTargetCount = slotCount;

        auto pipeline = VoidCore::RHI::GetDevice().CreatePipeline(pipelineDesc);
        auto mat = new Material(shader, pipeline);

        for (uint16_t i = 0; i < header.textureCount; ++i)
        {
            if (ptr + sizeof(VoidCore::VCMT::TextureEntry) > end)
                return nullptr;
            VoidCore::VCMT::TextureEntry te{};
            std::memcpy(&te, ptr, sizeof(VoidCore::VCMT::TextureEntry));
            ptr += sizeof(VoidCore::VCMT::TextureEntry);

            if (ptr + te.pathLength > end)
                return nullptr;
            std::string texPath(reinterpret_cast<const char *>(ptr), te.pathLength);
            ptr += te.pathLength;

            if (Ref<Texture> tex = getTexture(texPath, te.srgb != 0))
                mat->SetTexture(te.slot, tex.Get());
        }

        for (uint16_t i = 0; i < header.floatCount; ++i)
        {
            if (ptr + sizeof(VoidCore::VCMT::FloatEntry) > end)
                return nullptr;
            VoidCore::VCMT::FloatEntry fe{};
            std::memcpy(&fe, ptr, sizeof(VoidCore::VCMT::FloatEntry));
            ptr += sizeof(VoidCore::VCMT::FloatEntry);

            if (ptr + fe.nameLength > end)
                return nullptr;
            std::string name(reinterpret_cast<const char *>(ptr), fe.nameLength);
            ptr += fe.nameLength;

            mat->SetFloat(name, fe.value);
        }

        for (uint16_t i = 0; i < header.vectorCount; ++i)
        {
            if (ptr + sizeof(VoidCore::VCMT::VectorEntry) > end)
                return nullptr;
            VoidCore::VCMT::VectorEntry ve{};
            std::memcpy(&ve, ptr, sizeof(VoidCore::VCMT::VectorEntry));
            ptr += sizeof(VoidCore::VCMT::VectorEntry);

            if (ptr + ve.nameLength > end)
                return nullptr;
            std::string name(reinterpret_cast<const char *>(ptr), ve.nameLength);
            ptr += ve.nameLength;

            mat->SetVector(name, glm::vec4(ve.value[0], ve.value[1], ve.value[2], ve.value[3]));
        }

        return mat;
    }

private:
    static VoidCore::RHI::PrimitiveTopology ToRHITopology(VoidCore::VCMT::Topology t)
    {
        switch (t)
        {
        case VoidCore::VCMT::Topology::TriangleStrip: return VoidCore::RHI::PrimitiveTopology::TriangleStrip;
        case VoidCore::VCMT::Topology::LineList:      return VoidCore::RHI::PrimitiveTopology::LineList;
        case VoidCore::VCMT::Topology::PointList:     return VoidCore::RHI::PrimitiveTopology::PointList;
        default:                                       return VoidCore::RHI::PrimitiveTopology::TriangleList;
        }
    }

    static VoidCore::RHI::CullMode ToRHICullMode(VoidCore::VCMT::CullMode c)
    {
        switch (c)
        {
        case VoidCore::VCMT::CullMode::Back:  return VoidCore::RHI::CullMode::Back;
        case VoidCore::VCMT::CullMode::Front: return VoidCore::RHI::CullMode::Front;
        default:                               return VoidCore::RHI::CullMode::None;
        }
    }

    static VoidCore::RHI::FrontFace ToRHIFrontFace(VoidCore::VCMT::FrontFace f)
    {
        return f == VoidCore::VCMT::FrontFace::Clockwise
                   ? VoidCore::RHI::FrontFace::Clockwise
                   : VoidCore::RHI::FrontFace::CounterClockwise;
    }

    static VoidCore::RHI::CompareOp ToRHICompareOp(VoidCore::VCMT::CompareOp op)
    {
        return op == VoidCore::VCMT::CompareOp::LessEqual
                   ? VoidCore::RHI::CompareOp::LessEqual
                   : VoidCore::RHI::CompareOp::Less;
    }

    static VoidCore::RHI::BlendFactor ToRHIBlendFactor(VoidCore::VCMT::BlendFactor bf)
    {
        switch (bf)
        {
        case VoidCore::VCMT::BlendFactor::Zero:             return VoidCore::RHI::BlendFactor::Zero;
        case VoidCore::VCMT::BlendFactor::SrcColor:         return VoidCore::RHI::BlendFactor::SrcColor;
        case VoidCore::VCMT::BlendFactor::OneMinusSrcColor: return VoidCore::RHI::BlendFactor::OneMinusSrcColor;
        case VoidCore::VCMT::BlendFactor::DstColor:         return VoidCore::RHI::BlendFactor::DstColor;
        case VoidCore::VCMT::BlendFactor::OneMinusDstColor: return VoidCore::RHI::BlendFactor::OneMinusDstColor;
        case VoidCore::VCMT::BlendFactor::SrcAlpha:         return VoidCore::RHI::BlendFactor::SrcAlpha;
        case VoidCore::VCMT::BlendFactor::OneMinusSrcAlpha: return VoidCore::RHI::BlendFactor::OneMinusSrcAlpha;
        case VoidCore::VCMT::BlendFactor::DstAlpha:         return VoidCore::RHI::BlendFactor::DstAlpha;
        case VoidCore::VCMT::BlendFactor::OneMinusDstAlpha: return VoidCore::RHI::BlendFactor::OneMinusDstAlpha;
        default:                                             return VoidCore::RHI::BlendFactor::One;
        }
    }

    static VoidCore::RHI::BlendOp ToRHIBlendOp(VoidCore::VCMT::BlendOp op)
    {
        switch (op)
        {
        case VoidCore::VCMT::BlendOp::Subtract:        return VoidCore::RHI::BlendOp::Subtract;
        case VoidCore::VCMT::BlendOp::ReverseSubtract: return VoidCore::RHI::BlendOp::ReverseSubtract;
        case VoidCore::VCMT::BlendOp::Min:             return VoidCore::RHI::BlendOp::Min;
        case VoidCore::VCMT::BlendOp::Max:             return VoidCore::RHI::BlendOp::Max;
        default:                                        return VoidCore::RHI::BlendOp::Add;
        }
    }
};
