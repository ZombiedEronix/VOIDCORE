#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace VoidCore::VCMT
{
    class Compiler
    {
    public:
        static bool CompileFromString(const std::string &yamlText, const std::string &debugPath, std::vector<uint8_t> &outBinary);
        static bool CompileFromFile(const std::string &filePath, std::vector<uint8_t> &outBinary);
    };
}
