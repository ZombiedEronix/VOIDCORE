#pragma once

#include <memory>
#include <string>
#include <glm/glm.hpp>
#include <yaml-cpp/yaml.h>

#include "Entity/Material.hpp"
#include "Assets/File.hpp"
#include "Core/Debug.h"
#include "Device/RHITypes.hpp"
#include "Core/GarbageCollector/Ref.hpp"

class MaterialLoader
{
public:
    template <typename ShaderResolver, typename TextureResolver>
    static Ref<Material> LoadYAML(const VoidCore::Assets::File &asset, ShaderResolver &&getShader, TextureResolver &&getTexture)
    {
        try
        {
            YAML::Node root = YAML::Load(asset.AsString());

            if (!root["shader"])
            {
                Debug::LogError("MaterialLoader: Missing 'shader' field in " + asset.GetPath());
                return nullptr;
            }

            std::string shaderPath = root["shader"].as<std::string>();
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

            YAML::Node pipelineNode = root["pipeline"];
            if (!pipelineNode)
            {
                Debug::LogError("Material: pipeline is not found");
                return nullptr;
            }
            else
            {
                //==============PrimitiveTopology==============
                std::string primitiveTopology = pipelineNode["primitiveTopology"].as<std::string>("TriangleList");
                pipelineDesc.topology = ParsePrimitiveTopology(primitiveTopology);
                //==============PrimitiveTopology==============

                //==============RASTERIZER==============
                if (YAML::Node rasterizerState = pipelineNode["rasterizer"]; rasterizerState)
                {
                    std::string cullMode = rasterizerState["cullMode"].as<std::string>("Back");
                    std::string frontFace = rasterizerState["frontFace"].as<std::string>("CounterClockwise");

                    pipelineDesc.rasterizer.cullMode = ParseCullMode(cullMode);
                    pipelineDesc.rasterizer.frontFace = ParseFrontFace(frontFace);
                }
                //==============RASTERIZER==============

                //==============DEPTH==============
                if (YAML::Node depthNode = pipelineNode["depth"]; depthNode)
                {
                    bool testEnable = depthNode["testEnable"].as<bool>(true);
                    bool writeEnable = depthNode["writeEnable"].as<bool>(true);
                    std::string compareOp = depthNode["compareOp"].as<std::string>("Less");

                    pipelineDesc.depth.testEnable = testEnable;
                    pipelineDesc.depth.writeEnable = writeEnable;
                    pipelineDesc.depth.compareOp = ParseCompareOp(compareOp);
                }
                //==============DEPTH==============

                //==============BLEND==============
                YAML::Node blendNode = pipelineNode["blend"];
                if (!blendNode)
                {
                    Debug::LogError("Material: blend is not found");
                }
                else
                {
                    int slot = 0;
                    for (const auto &bl : blendNode)
                    {
                        if (slot >= VoidCore::RHI::kMaxColorTargets)
                            break;

                        pipelineDesc.blend[slot].enable = bl["enable"].as<bool>(false);
                        pipelineDesc.blend[slot].srcColor = ParseBlendFactor(bl["srcColor"].as<std::string>("One"));
                        pipelineDesc.blend[slot].dstColor = ParseBlendFactor(bl["dstColor"].as<std::string>("Zero"));
                        pipelineDesc.blend[slot].colorOp = ParseBlendOp(bl["colorOp"].as<std::string>("Add"));
                        pipelineDesc.blend[slot].srcAlpha = ParseBlendFactor(bl["srcAlpha"].as<std::string>("One"));
                        pipelineDesc.blend[slot].dstAlpha = ParseBlendFactor(bl["dstAlpha"].as<std::string>("Zero"));
                        pipelineDesc.blend[slot].alphaOp = ParseBlendOp(bl["alphaOp"].as<std::string>("Add"));
                        slot++;
                    }
                    if (slot > 0)
                    {
                        pipelineDesc.colorTargetCount = slot;
                    }
                }
                //==============BLEND==============
            }

            auto pipeline = VoidCore::RHI::GetDevice().CreatePipeline(pipelineDesc);
            auto mat = new Material(shader, pipeline);

            if (auto textures = root["textures"])
            {
                for (const auto &it : textures)
                {
                    uint32_t slot = it.first.as<uint32_t>();
                    std::string texPath;
                    bool srgb = false;

                    if (it.second.IsScalar())
                    {
                        texPath = it.second.as<std::string>();
                    }
                    else if (it.second.IsMap())
                    {
                        if (it.second["path"])
                            texPath = it.second["path"].as<std::string>();
                        if (it.second["srgb"])
                            srgb = it.second["srgb"].as<bool>();
                    }

                    if (!texPath.empty())
                    {
                        Ref<Texture> tex = getTexture(texPath, srgb);
                        if (tex)
                        {
                            mat->SetTexture(slot, tex.Get());
                        }
                    }
                }
            }

            if (auto floats = root["floats"])
            {
                for (const auto &it : floats)
                {
                    mat->SetFloat(it.first.as<std::string>(), it.second.as<float>());
                }
            }

            if (auto vectors = root["vectors"])
            {
                for (const auto &it : vectors)
                {
                    std::string name = it.first.as<std::string>();
                    const auto &seq = it.second;
                    if (seq.IsSequence() && seq.size() >= 4)
                    {
                        glm::vec4 v(
                            seq[0].as<float>(),
                            seq[1].as<float>(),
                            seq[2].as<float>(),
                            seq[3].as<float>());
                        mat->SetVector(name, v);
                    }
                }
            }

            return mat;
        }
        catch (const YAML::Exception &e)
        {
            Debug::LogError("MaterialLoader: YAML parse error in " + asset.GetPath() + " -> " + e.what());
            return nullptr;
        }
    }

private:
    template <typename EnumType>
    static EnumType StringToEnum(const std::string &str, const std::unordered_map<std::string, EnumType> &map, EnumType fallback)
    {
        auto it = map.find(str);
        if (it != map.end())
            return it->second;

        Debug::LogError("MaterialLoader: Unknown enum string -> " + str);
        return fallback;
    }

    static VoidCore::RHI::BlendFactor ParseBlendFactor(const std::string &str)
    {
        using namespace VoidCore::RHI;
        static const std::unordered_map<std::string, BlendFactor> table = {
            {"Zero", BlendFactor::Zero},
            {"One", BlendFactor::One},
            {"SrcColor", BlendFactor::SrcColor},
            {"OneMinusSrcColor", BlendFactor::OneMinusSrcColor},
            {"DstColor", BlendFactor::DstColor},
            {"OneMinusDstColor", BlendFactor::OneMinusDstColor},
            {"SrcAlpha", BlendFactor::SrcAlpha},
            {"OneMinusSrcAlpha", BlendFactor::OneMinusSrcAlpha},
            {"DstAlpha", BlendFactor::DstAlpha},
            {"OneMinusDstAlpha", BlendFactor::OneMinusDstAlpha}};
        return StringToEnum(str, table, BlendFactor::One);
    }

    static VoidCore::RHI::CullMode ParseCullMode(const std::string &str)
    {
        using namespace VoidCore::RHI;
        static const std::unordered_map<std::string, CullMode> table = {
            {"Back", CullMode::Back},
            {"Front", CullMode::Front},
            {"None", CullMode::None},
        };
        return StringToEnum(str, table, CullMode::None);
    }

    static VoidCore::RHI::BlendOp ParseBlendOp(const std::string &str)
    {
        using namespace VoidCore::RHI;
        static const std::unordered_map<std::string, BlendOp> table = {
            {"Add", BlendOp::Add},
            {"Subtract", BlendOp::Subtract},
            {"ReverseSubtract", BlendOp::ReverseSubtract},
            {"Min", BlendOp::Min},
            {"Max", BlendOp::Max}};
        return StringToEnum(str, table, BlendOp::Add);
    }

    static VoidCore::RHI::CompareOp ParseCompareOp(const std::string &str)
    {
        using namespace VoidCore::RHI;
        static const std::unordered_map<std::string, CompareOp> table = {
            {"Less", CompareOp::Less},
            {"LessEqual", CompareOp::LessEqual},
        };
        return StringToEnum(str, table, CompareOp::Less);
    }

    static VoidCore::RHI::PrimitiveTopology ParsePrimitiveTopology(const std::string &str)
    {
        using namespace VoidCore::RHI;
        static const std::unordered_map<std::string, PrimitiveTopology> table = {
            {"TriangleList", PrimitiveTopology::TriangleList},
            {"TriangleStrip", PrimitiveTopology::TriangleStrip},
            {"LineList", PrimitiveTopology::LineList},
            {"PointList", PrimitiveTopology::PointList},

        };
        return StringToEnum(str, table, PrimitiveTopology::TriangleList);
    }

    static VoidCore::RHI::FrontFace ParseFrontFace(const std::string &str)
    {
        using namespace VoidCore::RHI;
        static const std::unordered_map<std::string, FrontFace> table = {
            {"CounterClockwise", FrontFace::CounterClockwise},
            {"Clockwise", FrontFace::Clockwise},
        };
        return StringToEnum(str, table, FrontFace::CounterClockwise);
    }
};
