#include "Compiler.hpp"
#include "VCMT.hpp"
#include "Debug.h"

#include <cstring>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <yaml-cpp/yaml.h>

namespace VoidCore::VCMT
{
    namespace
    {
        template <typename T>
        void AppendPOD(std::vector<uint8_t> &buf, const T &val)
        {
            const auto *ptr = reinterpret_cast<const uint8_t *>(&val);
            buf.insert(buf.end(), ptr, ptr + sizeof(T));
        }

        void AppendBytes(std::vector<uint8_t> &buf, const void *data, size_t size)
        {
            if (size == 0)
                return;
            const auto *ptr = static_cast<const uint8_t *>(data);
            buf.insert(buf.end(), ptr, ptr + size);
        }

        template <typename EnumType>
        EnumType LookupEnum(const std::string &str, const std::unordered_map<std::string, EnumType> &map, EnumType fallback)
        {
            auto it = map.find(str);
            if (it != map.end())
                return it->second;

            Debug::LogError("VCMATCompiler: Unknown enum string -> " + str);
            return fallback;
        }

        BlendFactor ParseBlendFactor(const std::string &str)
        {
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
            return LookupEnum(str, table, BlendFactor::One);
        }

        CullMode ParseCullMode(const std::string &str)
        {
            static const std::unordered_map<std::string, CullMode> table = {
                {"Back", CullMode::Back},
                {"Front", CullMode::Front},
                {"None", CullMode::None}};
            return LookupEnum(str, table, CullMode::None);
        }

        BlendOp ParseBlendOp(const std::string &str)
        {
            static const std::unordered_map<std::string, BlendOp> table = {
                {"Add", BlendOp::Add},
                {"Subtract", BlendOp::Subtract},
                {"ReverseSubtract", BlendOp::ReverseSubtract},
                {"Min", BlendOp::Min},
                {"Max", BlendOp::Max}};
            return LookupEnum(str, table, BlendOp::Add);
        }

        CompareOp ParseCompareOp(const std::string &str)
        {
            static const std::unordered_map<std::string, CompareOp> table = {
                {"Less", CompareOp::Less},
                {"LessEqual", CompareOp::LessEqual}};
            return LookupEnum(str, table, CompareOp::Less);
        }

        Topology ParseTopology(const std::string &str)
        {
            static const std::unordered_map<std::string, Topology> table = {
                {"TriangleList", Topology::TriangleList},
                {"TriangleStrip", Topology::TriangleStrip},
                {"LineList", Topology::LineList},
                {"PointList", Topology::PointList}};
            return LookupEnum(str, table, Topology::TriangleList);
        }

        FrontFace ParseFrontFace(const std::string &str)
        {
            static const std::unordered_map<std::string, FrontFace> table = {
                {"CounterClockwise", FrontFace::CounterClockwise},
                {"Clockwise", FrontFace::Clockwise}};
            return LookupEnum(str, table, FrontFace::CounterClockwise);
        }
    }

    bool Compiler::CompileFromString(const std::string &yamlText, const std::string &debugPath, std::vector<uint8_t> &outBinary)
    {
        try
        {
            YAML::Node root = YAML::Load(yamlText);

            if (!root["shader"])
            {
                Debug::LogError("VCMATCompiler: Missing 'shader' field in " + debugPath);
                return false;
            }

            YAML::Node pipelineNode = root["pipeline"];
            if (!pipelineNode)
            {
                Debug::LogError("VCMATCompiler: Missing 'pipeline' field in " + debugPath);
                return false;
            }

            std::string shaderPath = root["shader"].as<std::string>();

            Header header{};
            header.shaderPathLength = static_cast<uint16_t>(shaderPath.size());
            header.topology = ParseTopology(pipelineNode["primitiveTopology"].as<std::string>("TriangleList"));

            if (YAML::Node rasterizer = pipelineNode["rasterizer"]; rasterizer)
            {
                header.cullMode = ParseCullMode(rasterizer["cullMode"].as<std::string>("Back"));
                header.frontFace = ParseFrontFace(rasterizer["frontFace"].as<std::string>("CounterClockwise"));
            }

            if (YAML::Node depth = pipelineNode["depth"]; depth)
            {
                header.depthTestEnable = depth["testEnable"].as<bool>(true) ? 1 : 0;
                header.depthWriteEnable = depth["writeEnable"].as<bool>(true) ? 1 : 0;
                header.depthCompareOp = ParseCompareOp(depth["compareOp"].as<std::string>("Less"));
            }

            std::vector<BlendState> blends;
            if (YAML::Node blendNode = pipelineNode["blend"]; blendNode)
            {
                for (const auto &bl : blendNode)
                {
                    if (blends.size() >= 8)
                        break;
                    BlendState bs{};
                    bs.enable = bl["enable"].as<bool>(false) ? 1 : 0;
                    bs.srcColor = ParseBlendFactor(bl["srcColor"].as<std::string>("One"));
                    bs.dstColor = ParseBlendFactor(bl["dstColor"].as<std::string>("Zero"));
                    bs.colorOp = ParseBlendOp(bl["colorOp"].as<std::string>("Add"));
                    bs.srcAlpha = ParseBlendFactor(bl["srcAlpha"].as<std::string>("One"));
                    bs.dstAlpha = ParseBlendFactor(bl["dstAlpha"].as<std::string>("Zero"));
                    bs.alphaOp = ParseBlendOp(bl["alphaOp"].as<std::string>("Add"));
                    blends.push_back(bs);
                }
            }
            header.blendCount = static_cast<uint8_t>(blends.size());

            struct TempTex
            {
                uint32_t slot;
                bool srgb;
                std::string path;
            };
            std::vector<TempTex> textures;
            if (auto texNode = root["textures"])
            {
                for (const auto &it : texNode)
                {
                    TempTex t{};
                    t.slot = it.first.as<uint32_t>();
                    if (it.second.IsScalar())
                    {
                        t.path = it.second.as<std::string>();
                    }
                    else if (it.second.IsMap())
                    {
                        if (it.second["path"])
                            t.path = it.second["path"].as<std::string>();
                        if (it.second["srgb"])
                            t.srgb = it.second["srgb"].as<bool>();
                    }
                    if (!t.path.empty())
                        textures.push_back(std::move(t));
                }
            }
            header.textureCount = static_cast<uint16_t>(textures.size());

            std::vector<std::pair<std::string, float>> floats;
            if (auto floatNode = root["floats"])
            {
                for (const auto &it : floatNode)
                {
                    floats.emplace_back(it.first.as<std::string>(), it.second.as<float>());
                }
            }
            header.floatCount = static_cast<uint16_t>(floats.size());

            struct TempVec
            {
                std::string name;
                float v[4];
            };
            std::vector<TempVec> vectors;
            if (auto vecNode = root["vectors"])
            {
                for (const auto &it : vecNode)
                {
                    const auto &seq = it.second;
                    if (seq.IsSequence() && seq.size() >= 4)
                    {
                        TempVec tv{};
                        tv.name = it.first.as<std::string>();
                        for (int i = 0; i < 4; ++i)
                            tv.v[i] = seq[i].as<float>();
                        vectors.push_back(std::move(tv));
                    }
                }
            }
            header.vectorCount = static_cast<uint16_t>(vectors.size());

            outBinary.clear();
            AppendPOD(outBinary, header);
            AppendBytes(outBinary, shaderPath.data(), shaderPath.size());

            for (const auto &bs : blends)
                AppendPOD(outBinary, bs);

            for (const auto &t : textures)
            {
                TextureEntry te{};
                te.slot = t.slot;
                te.srgb = t.srgb ? 1 : 0;
                te.pathLength = static_cast<uint16_t>(t.path.size());
                AppendPOD(outBinary, te);
                AppendBytes(outBinary, t.path.data(), t.path.size());
            }

            for (const auto &[name, val] : floats)
            {
                FloatEntry fe{};
                fe.nameLength = static_cast<uint16_t>(name.size());
                fe.value = val;
                AppendPOD(outBinary, fe);
                AppendBytes(outBinary, name.data(), name.size());
            }

            for (const auto &tv : vectors)
            {
                VectorEntry ve{};
                ve.nameLength = static_cast<uint16_t>(tv.name.size());
                std::memcpy(ve.value, tv.v, sizeof(ve.value));
                AppendPOD(outBinary, ve);
                AppendBytes(outBinary, tv.name.data(), tv.name.size());
            }

            return true;
        }
        catch (const YAML::Exception &e)
        {
            Debug::LogError("VCMATCompiler: YAML parse error in " + debugPath + " -> " + e.what());
            return false;
        }
    }

    bool Compiler::CompileFromFile(const std::string &filePath, std::vector<uint8_t> &outBinary)
    {
        std::ifstream file(filePath);
        if (!file.is_open())
        {
            Debug::LogError("VCMATCompiler: Failed to open file -> " + filePath);
            return false;
        }
        std::stringstream ss;
        ss << file.rdbuf();
        return CompileFromString(ss.str(), filePath, outBinary);
    }
}
