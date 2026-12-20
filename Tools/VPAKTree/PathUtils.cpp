#include "PathUtils.hpp"

#include <algorithm>
#include <vector>
#include <sstream>
#include <iomanip>

namespace VPAKTREE
{
    std::string PathUtils::NormalizeDir(std::string path)
    {
        std::replace(path.begin(), path.end(), '\\', '/');
        while (!path.empty() && path.front() == '/')
            path.erase(path.begin());
        while (!path.empty() && path.back() == '/')
            path.pop_back();
        return path;
    }

    std::string PathUtils::ResolvePath(const std::string &cwd, const std::string &arg)
    {
        if (arg == "/" || arg == "~")
            return "";

        std::string combined = (!arg.empty() && arg.front() == '/')
                                   ? NormalizeDir(arg)
                                   : (cwd.empty() ? NormalizeDir(arg) : cwd + "/" + NormalizeDir(arg));

        std::vector<std::string> parts;
        std::stringstream ss(combined);
        std::string token;
        while (std::getline(ss, token, '/'))
        {
            if (token.empty() || token == ".")
                continue;
            if (token == "..")
            {
                if (!parts.empty())
                    parts.pop_back();
            }
            else
            {
                parts.push_back(token);
            }
        }

        std::string result;
        for (size_t i = 0; i < parts.size(); ++i)
        {
            if (i > 0)
                result += '/';
            result += parts[i];
        }
        return result;
    }

    std::string PathUtils::FormatSize(uint64_t bytes)
    {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1);
        if (bytes >= 1024 * 1024)
            oss << (bytes / (1024.0 * 1024.0)) << " MB";
        else if (bytes >= 1024)
            oss << (bytes / 1024.0) << " KB";
        else
            oss << bytes << " B";
        return oss.str();
    }
}
