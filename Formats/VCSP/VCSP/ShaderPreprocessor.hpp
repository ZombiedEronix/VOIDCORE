#pragma once
#include <filesystem>
#include <string>
#include <unordered_set>


namespace fs = std::filesystem;

class ShaderPreprocessor
{
public:
    static bool Preprocess(const fs::path &filePath, const fs::path &gameAssets, const fs::path &engineAssets, std::string &vsOut, std::string &fsOut);

private:
    static std::string PreprocessRecursive(const fs::path &filePath, const fs::path &gameAssets, const fs::path &engineAssets, std::unordered_set<std::string> &includedFiles);
    static bool SplitSections(const std::string &fullSource, std::string &vsOut, std::string &fsOut);
    static fs::path ResolveInclude(const std::string &incName, const fs::path &currentDir, const fs::path &gameAssets, const fs::path &engineAssets);
};