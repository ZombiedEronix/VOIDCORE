#pragma once
#include <string>
#include <algorithm>
#include <unordered_map>
#include <Vector4.hpp>
#include "Device/RHI.hpp"
#include "Assets/Shader.hpp"
#include "Assets/Texture.hpp"
#include "Debug.h"
#include "Object.hpp"
#include <cstring>
// #include "UI/Structures/Color.hpp"

class Material : public Object
{
    inline static std::vector<const Material *> dirtyMaterials;

public:
    Material(const Shader *shader, VoidCore::RHI::VRef<VoidCore::RHI::IPipeline> pipeline)
        : shader(shader), pipeline(pipeline)
    {
        if (!shader)
            return;

        const auto &layout = shader->GetMaterialLayout();
        if (layout.IsValid())
        {
            cpuBuffer.resize(layout.totalSize, 0);

            VoidCore::RHI::BufferDesc bd;
            bd.size = layout.totalSize;
            bd.usage = VoidCore::RHI::BufferUsage::Uniform;
            bd.memory = VoidCore::RHI::MemoryType::Dynamic;
            bd.debugName = "MaterialUniformBuffer";
            uniformBuffer = VoidCore::RHI::GetDevice().CreateBuffer(bd);
        }
    }

    ~Material()
    {
        if (isDirty)
        {
            dirtyMaterials.erase(
                std::remove(dirtyMaterials.begin(), dirtyMaterials.end(), this),
                dirtyMaterials.end());
        }
    }

    const Shader *GetShader() const { return shader; }

    void SetTexture(uint32_t slot, Texture *tex)
    {
        if (slot < VoidCore::RHI::kMaxTextureSlots)
        {
            assetTextures[slot] = tex;
            rhiTextures[slot] = tex ? tex->GetRHI() : nullptr;
            rhiSamplers[slot] = tex ? tex->GetSampler() : nullptr;
        }
    }

    void SetTexture(uint32_t slot, VoidCore::RHI::ITexture *tex, VoidCore::RHI::ISampler *sampler = nullptr)
    {
        if (slot < VoidCore::RHI::kMaxTextureSlots)
        {
            assetTextures[slot] = nullptr;
            rhiTextures[slot] = tex;
            rhiSamplers[slot] = sampler;
        }
    }

    void SetFloat(const std::string &name, float value)
    {
        if (!shader || cpuBuffer.empty())
            return;

        const auto &fields = shader->GetMaterialLayout().fields;
        auto it = fields.find(name);
        if (it != fields.end() && it->second.size >= sizeof(float))
        {
            std::memcpy(cpuBuffer.data() + it->second.offset, &value, sizeof(float));

            MarkDirty();
        }
    }

    void SetVector(const std::string &name, const VoidCore::Vector4 &value)
    {
        if (!shader || cpuBuffer.empty())
            return;

        const auto &fields = shader->GetMaterialLayout().fields;
        auto it = fields.find(name);
        if (it != fields.end())
        {
            size_t copySize = std::min<size_t>(it->second.size, sizeof(VoidCore::Vector4));
            std::memcpy(cpuBuffer.data() + it->second.offset, &value, copySize);

            MarkDirty();
        }
    }

    // void SetColor(const std::string &name, const Color &color)
    // {
    //     SetVector(name, VoidCore::Vector4(color.r, color.g, color.b, color.a));
    // }

    static void UpdateAll(VoidCore::RHI::ICommandList *cmd)
    {
        if (!cmd || dirtyMaterials.empty())
            return;

        for (const Material *mat : dirtyMaterials)
        {
            mat->Upload(cmd);
        }
        dirtyMaterials.clear();
    }

    void Upload(VoidCore::RHI::ICommandList *cmd) const
    {
        if (uniformBuffer && !cpuBuffer.empty())
        {
            if (isDirty)
            {
                cmd->UpdateBuffer(uniformBuffer.get(), cpuBuffer.data(), cpuBuffer.size());
                isDirty = false;
            }
        }
    }

    //!!
    Material *Clone() const override
    {
        auto copy = new Material(shader, pipeline);

        if (!cpuBuffer.empty() && copy->cpuBuffer.size() == cpuBuffer.size())
        {
            copy->cpuBuffer = cpuBuffer;
        }

        for (uint32_t slot = 0; slot < VoidCore::RHI::kMaxTextureSlots; ++slot)
        {
            copy->assetTextures[slot] = assetTextures[slot];
            copy->rhiTextures[slot] = rhiTextures[slot];
            copy->rhiSamplers[slot] = rhiSamplers[slot];
        }

        return copy;
    }

    bool Apply(VoidCore::RHI::ICommandList *cmd, VoidCore::RHI::ISampler *defaultSampler = nullptr) const
    {
        if (!pipeline)
            return false;

        cmd->SetPipeline(pipeline.get());

        if (uniformBuffer && !cpuBuffer.empty())
        {
            cmd->SetUniformBuffer(shader->GetMaterialLayout().binding, uniformBuffer.get());
        }

        for (uint32_t slot = 0; slot < VoidCore::RHI::kMaxTextureSlots; ++slot)
        {
            if (rhiTextures[slot])
            {
                auto sampler = rhiSamplers[slot] ? rhiSamplers[slot] : defaultSampler;
                cmd->SetTexture(slot, rhiTextures[slot], sampler);
            }
            else if (assetTextures[slot])
            {
                cmd->SetTexture(slot, assetTextures[slot]->GetRHI(), assetTextures[slot]->GetSampler());
            }
        }
        return true;
    }

    VoidCore::RHI::IPipeline *GetPipeline() const { return pipeline.get(); }

private:

    void MarkDirty()
    {
        if (!isDirty)
        {
            dirtyMaterials.push_back(this);
            isDirty = true;
        }
    }

    const Shader *shader = nullptr;

    Texture *assetTextures[VoidCore::RHI::kMaxTextureSlots] = {};
    VoidCore::RHI::ITexture *rhiTextures[VoidCore::RHI::kMaxTextureSlots] = {};
    VoidCore::RHI::ISampler *rhiSamplers[VoidCore::RHI::kMaxTextureSlots] = {};

    std::unordered_map<std::string, float> floatParams;
    std::unordered_map<std::string, VoidCore::Vector4> vectorParams;
    VoidCore::RHI::VRef<VoidCore::RHI::IBuffer> uniformBuffer;

    std::vector<uint8_t> cpuBuffer;
    mutable bool isDirty = false;

    VoidCore::RHI::VRef<VoidCore::RHI::IPipeline> pipeline;
};
