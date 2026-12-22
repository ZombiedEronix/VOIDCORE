#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "VPAKWriter.hpp"
#include "VCSP/SPIRVBuilder.hpp"
#include "VCSP/GLSL/Compiler.hpp"
#include "VCSP/ShaderPreprocessor.hpp"

#include "VCMT/Compiler.hpp"

namespace fs = std::filesystem;
using namespace VoidCore;
using namespace VoidPacker;

struct PackerOptions
{
    fs::path engineAssets;
    fs::path gameAssets;
    fs::path outputPak;
    uint32_t priority = 0;
    std::vector<std::string> dependencies;
    bool noCompress = false;
};

bool ReadArguments(int argc, char **argv, PackerOptions &opts)
{
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--engine-assets" && i + 1 < argc)
            opts.engineAssets = argv[++i];
        else if (arg == "--game-assets" && i + 1 < argc)
            opts.gameAssets = argv[++i];
        else if (arg == "--output" && i + 1 < argc)
            opts.outputPak = argv[++i];
        else if (arg == "--priority" && i + 1 < argc)
            opts.priority = static_cast<uint32_t>(std::stoul(argv[++i]));
        else if (arg == "--depend" && i + 1 < argc)
            opts.dependencies.emplace_back(argv[++i]);
        else if (arg == "--no-compress")
            opts.noCompress = true;
    }

    if (opts.outputPak.empty())
    {
        // Debug::LogError("Usage: VoidPacker --engine-assets <dir> --game-assets <dir> --output <file.vpak> [--priority <N>] [--depend <other.vpak>] [--no-compress]\n");
        return false;
    }
    return true;
}

void CollectDir(const fs::path &dir, std::unordered_map<std::string, fs::path> &filesToPack)
{
    if (dir.empty() || !fs::exists(dir))
        return;

    for (const auto &entry : fs::recursive_directory_iterator(dir))
    {
        if (entry.is_regular_file())
        {
            std::string relPath = fs::relative(entry.path(), dir).generic_string();
            filesToPack[relPath] = entry.path();
        }
    }
}

int main(int argc, char **argv)
{
    PackerOptions opts;
    if (!ReadArguments(argc, argv, opts))
        return 1;

    std::unordered_map<std::string, fs::path> filesToPack;
    CollectDir(opts.engineAssets, filesToPack);
    CollectDir(opts.gameAssets, filesToPack);

    VPAK::AssetPakWriter writer;
    writer.SetPriority(opts.priority);
    for (const auto &dep : opts.dependencies)
    {
        writer.AddDependency(dep);
    }

    size_t packedCount = 0;

    for (const auto &[relPath, fullPath] : filesToPack)
    {
        // Debug::Log("Building: ", relPath);

        if (fullPath.extension() == ".glsl")
        {
            std::string vsSrc, fsSrc;
            if (!ShaderPreprocessor::Preprocess(fullPath, opts.gameAssets, opts.engineAssets, vsSrc, fsSrc))
            {
                // Debug::LogError("Failed to preprocess shader: ", relPath);
                continue;
            }

            std::vector<uint32_t> vsBin = GLSL::Compiler::CompileShader(vsSrc, GLSL::ShaderStage::Vertex, relPath + " [VS]");
            std::vector<uint32_t> fsBin = GLSL::Compiler::CompileShader(fsSrc, GLSL::ShaderStage::Fragment, relPath + " [FS]");

            if (vsBin.empty() || fsBin.empty())
            {
                // Debug::LogError("Failed to compile shader: ", relPath);
                return 1;
            }

            std::vector<uint8_t> vcspBin = SPIRV::Builder::BuildVCSPBinary(vsBin, fsBin);
            std::string archivePath = fs::path(relPath).replace_extension(".vcsp").generic_string();

            writer.AddFileFromMemory(archivePath, vcspBin, !opts.noCompress);
            ++packedCount;
        }
        else if (fullPath.extension() == ".mat")
        {
            std::vector<uint8_t> vcmtBin;

            if (!VoidCore::VCMT::Compiler::CompileFromFile(fullPath.string(), vcmtBin))
            {
                // Debug::LogError("Failed to compile material: ", relPath);
                return 1;
            }

            std::string archivePath = fs::path(relPath).replace_extension(".vcmt").generic_string();

            writer.AddFileFromMemory(archivePath, vcmtBin, !opts.noCompress);
        }
        else
        {
            if (!writer.AddFileFromDisk(relPath, fullPath.string(), !opts.noCompress))
            {
                // Debug::LogError("Failed to read file: ", fullPath);
                continue;
            }
            ++packedCount;
        }
    }

    fs::create_directories(opts.outputPak.parent_path());
    if (!writer.Build(opts.outputPak.string()))
    {
        // Debug::LogError("Failed to write output VPAK: ", opts.outputPak, "\n");
        return 1;
    }

    // Debug::Log("Packed ", packedCount, " assets into ", opts.outputPak, "\n");
    return 0;
}
