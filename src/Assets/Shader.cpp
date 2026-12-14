#include <fstream>
#include <unordered_set>
#include <spirv-reflect/spirv_reflect.c>

#include "Shader.hpp"
#include "Core/Debug.h"
#include "Assets/VCSP/VCSP.hpp"
#include <cstring>
#include <algorithm>
#include "Device/Reflect.hpp"

using namespace VoidCore::RHI;

void ReflectShaderStage(const void *spirvCode, size_t spirvSize, MaterialBuffer &outLayout, std::vector<VoidCore::RHI::VertexAttribute> &outAttributes, std::vector<VoidCore::RHI::VertexBufferLayout> &outBuffers)
{
    SpvReflectShaderModule module;
    if (spvReflectCreateShaderModule(spirvSize, spirvCode, &module) != SPV_REFLECT_RESULT_SUCCESS)
    {
        Debug::LogError("Shader: Failed to reflect SPIR-V module");
        return;
    }

    // LAYOUTS
    if (module.shader_stage == SPV_REFLECT_SHADER_STAGE_VERTEX_BIT)
    {
        uint32_t inputCount = 0;
        spvReflectEnumerateInputVariables(&module, &inputCount, nullptr);
        std::vector<SpvReflectInterfaceVariable *> inputs(inputCount);
        spvReflectEnumerateInputVariables(&module, &inputCount, inputs.data());

        //=======================================================================

        std::sort(inputs.begin(), inputs.end(), [](const auto *a, const auto *b)
                  { return a->location < b->location; });

        uint32_t vertexoffset = 0;
        uint32_t instanceoffset = 0;

        for (const auto *var : inputs)
        {
            if (var->decoration_flags & SPV_REFLECT_DECORATION_BUILT_IN)
                continue;

            VoidCore::RHI::Format fmt = VoidCore::RHI::ReflectUtils::SpvFormatToRHI(var->format);
            uint32_t size = VoidCore::RHI::ReflectUtils::GetFormatStride(fmt);

            if (var->type_description && var->type_description->op == SpvOpTypeMatrix)
            {
                uint32_t cols = var->type_description->traits.numeric.matrix.column_count;
                for (uint32_t c = 0; c < cols; ++c)
                {
                    outAttributes.push_back({var->location + c, fmt, instanceoffset, 1});
                    instanceoffset += size;
                }
            }
            else if (fmt != VoidCore::RHI::Format::Unknown && size > 0)
            {
                outAttributes.push_back({var->location, fmt, vertexoffset, 0});
                vertexoffset += size;
            }
        }

        if (vertexoffset > 0)
        {
            outBuffers.push_back({vertexoffset, VoidCore::RHI::VertexInputRate::PerVertex});
        }

        if (instanceoffset > 0)
        {
            outBuffers.push_back({instanceoffset, VoidCore::RHI::VertexInputRate::PerInstance});
        }
    }

    //=======================================================================
    uint32_t count = 0;
    spvReflectEnumerateDescriptorBindings(&module, &count, nullptr);
    std::vector<SpvReflectDescriptorBinding *> bindings(count);
    spvReflectEnumerateDescriptorBindings(&module, &count, bindings.data());

    for (const auto *b : bindings)
    {
        if (b->descriptor_type == SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER && b->binding == 1)
        {
            outLayout.binding = b->binding;
            outLayout.totalSize = b->block.size;

            for (uint32_t i = 0; i < b->block.member_count; ++i)
            {
                const auto &member = b->block.members[i];
                if (member.name && member.name[0] != '\0')
                {
                    outLayout.fields[member.name] = {member.offset, member.size};
                }
            }
            break;
        }
    }

    spvReflectDestroyShaderModule(&module);
}

Shader::Shader(const void *data, size_t byteSize, const char *debugName)
{
    auto &device = GetDevice();

    if (!data || byteSize < sizeof(VoidCore::VCSP::Header))
    {
        Debug::LogError("Invalid VCSP data size: ", debugName ? debugName : "unknown");
        return;
    }

    const auto *header = reinterpret_cast<const VoidCore::VCSP::Header *>(data);
    if (std::memcmp(header->magic, "VCSP", 4) != 0 || header->version != 1)
    {
        Debug::LogError("Bad VCSP magic or version in: ", debugName ? debugName : "unknown");
        return;
    }

    if (sizeof(VoidCore::VCSP::Header) + header->vsSize + header->fsSize > byteSize)
    {
        Debug::LogError("Corrupted VCSP section sizes in: ", debugName ? debugName : "unknown");
        return;
    }

    const uint8_t *bytes = static_cast<const uint8_t *>(data);
    const void *vsCode = bytes + sizeof(VoidCore::VCSP::Header);
    const void *fsCode = bytes + sizeof(VoidCore::VCSP::Header) + header->vsSize;

    VoidCore::RHI::ShaderDesc d;
    d.format = VoidCore::RHI::ShaderFormat::SPIRV;
    d.debugName = debugName;

    d.stage = VoidCore::RHI::ShaderStage::Vertex;
    d.code = vsCode;
    d.codeSize = header->vsSize;
    vs = device.CreateShader(d);

    d.stage = VoidCore::RHI::ShaderStage::Fragment;
    d.code = fsCode;
    d.codeSize = header->fsSize;
    fs = device.CreateShader(d);

    ReflectShaderStage(fsCode, header->fsSize, materialLayout, vertexAttributes, vertexBuffers);
    ReflectShaderStage(vsCode, header->vsSize, materialLayout, vertexAttributes, vertexBuffers);
}
