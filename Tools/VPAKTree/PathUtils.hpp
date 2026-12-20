#pragma once

#include <string>
#include <cstdint>

namespace VPAKTREE
{
    class PathUtils
    {
    public:
        static std::string NormalizeDir(std::string path);
        static std::string ResolvePath(const std::string &cwd, const std::string &arg);
        static std::string FormatSize(uint64_t bytes);
    };
}
