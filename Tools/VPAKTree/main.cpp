#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <string_view>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <set>
#include <map>
#include <cstring>
#include <cstdint>

#include "VPAK.hpp"

struct FileRecord
{
    std::string fullPath;
    uint64_t hash;
    uint64_t offset;
    uint32_t origSize;
    uint32_t compSize;
    bool lz4;
};

static std::string NormalizeDir(std::string path)
{
    std::replace(path.begin(), path.end(), '\\', '/');
    while (!path.empty() && path.front() == '/')
        path.erase(path.begin());
    while (!path.empty() && path.back() == '/')
        path.pop_back();
    return path;
}

static std::string ResolvePath(const std::string &cwd, const std::string &arg)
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

static std::string FormatSize(uint64_t bytes)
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

static void ListDir(const std::vector<FileRecord> &files, const std::string &cwd)
{
    std::set<std::string> subdirs;
    std::vector<const FileRecord *> directFiles;

    std::string prefix = cwd.empty() ? "" : cwd + "/";

    for (const auto &f : files)
    {
        if (!prefix.empty())
        {
            if (f.fullPath.compare(0, prefix.size(), prefix) != 0)
                continue;
        }

        std::string_view rest(f.fullPath.data() + prefix.size(), f.fullPath.size() - prefix.size());
        size_t slashPos = rest.find('/');
        if (slashPos != std::string_view::npos)
        {
            subdirs.emplace(rest.substr(0, slashPos));
        }
        else
        {
            directFiles.push_back(&f);
        }
    }

    std::cout << "\n"
              << std::left
              << std::setw(38) << "Name"
              << std::setw(12) << "Orig"
              << std::setw(12) << "Comp"
              << std::setw(8) << "LZ4"
              << "Hash\n";
    std::cout << std::string(86, '-') << "\n";

    if (!cwd.empty())
    {
        std::cout << std::left << std::setw(38) << "../"
                  << std::setw(12) << "<DIR>" << "\n";
    }

    for (const auto &d : subdirs)
    {
        std::cout << std::left << std::setw(38) << (d + "/")
                  << std::setw(12) << "<DIR>" << "\n";
    }

    for (const auto *f : directFiles)
    {
        size_t slash = f->fullPath.find_last_of('/');
        std::string fileName = (slash == std::string::npos) ? f->fullPath : f->fullPath.substr(slash + 1);

        std::cout << std::left
                  << std::setw(38) << fileName
                  << std::setw(12) << FormatSize(f->origSize)
                  << std::setw(12) << FormatSize(f->compSize)
                  << std::setw(8) << (f->lz4 ? "YES" : "NO")
                  << "0x" << std::hex << f->hash << std::dec << "\n";
    }

    std::cout << std::string(86, '-') << "\n";
    std::cout << "Папок: " << subdirs.size() << " | Файлов: " << directFiles.size() << "\n\n";
}

static bool DirExists(const std::vector<FileRecord> &files, const std::string &targetDir)
{
    if (targetDir.empty())
        return true;
    std::string prefix = targetDir + "/";
    for (const auto &f : files)
    {
        if (f.fullPath.compare(0, prefix.size(), prefix) == 0)
            return true;
    }
    return false;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Using: " << argv[0] << " <path_to_file.vpak>\n";
        return 1;
    }

    std::string pakPath = argv[1];
    std::ifstream file(pakPath, std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "Error: Failed to open " << pakPath << "\n";
        return 1;
    }

    VoidCore::VPAK::Header header{};
    file.read(reinterpret_cast<char *>(&header), sizeof(VoidCore::VPAK::Header));

    if (std::memcmp(header.magic, "VPAK", 4) != 0 || header.version != 2)
    {
        std::cerr << "Error: Invalid VPAK signature or unsupported version (expected v2)\n";
        return 1;
    }

    std::vector<std::string> dependencies;
    for (uint32_t i = 0; i < header.dependencyCount; ++i)
    {
        uint16_t len = 0;
        file.read(reinterpret_cast<char *>(&len), sizeof(len));
        std::string dep(len, '\0');
        if (len > 0)
            file.read(dep.data(), len);
        dependencies.push_back(std::move(dep));
    }

    file.seekg(static_cast<std::streamoff>(header.tocOffset), std::ios::beg);
    std::vector<VoidCore::VPAK::Entry> entries(header.fileCount);
    if (header.fileCount > 0)
        file.read(reinterpret_cast<char *>(entries.data()), header.fileCount * sizeof(VoidCore::VPAK::Entry));

    std::string stringTable;
    if (header.stringTableSize > 0)
    {
        stringTable.resize(header.stringTableSize);
        file.seekg(static_cast<std::streamoff>(header.stringTableOffset), std::ios::beg);
        file.read(stringTable.data(), static_cast<std::streamsize>(header.stringTableSize));
    }

    std::vector<FileRecord> files;
    files.reserve(entries.size());
    uint64_t totalOrig = 0;
    uint64_t totalComp = 0;

    for (const auto &e : entries)
    {
        totalOrig += e.originalSize;
        totalComp += e.compressedSize;

        std::string path = "<stripped>";
        if (e.nameLength > 0 && static_cast<uint64_t>(e.nameOffset) + e.nameLength <= stringTable.size())
            path.assign(stringTable.data() + e.nameOffset, e.nameLength);

        path = NormalizeDir(path);
        files.push_back({std::move(path),
                         e.pathHash,
                         e.dataOffset,
                         e.originalSize,
                         e.compressedSize,
                         e.compressionType == static_cast<uint8_t>(VoidCore::VPAK::CompressionType::LZ4)});
    }

    std::cout << "=== VPAK2 Shell: " << pakPath << " ===\n"
              << "Files: " << header.fileCount
              << " | Priority: " << header.priority
              << " | Size: " << FormatSize(totalOrig) << " -> " << FormatSize(totalComp) << "\n"
              << "Команды: ls, cd <dir>, cd .., cd /, find <text>, info, exit\n";

    std::string cwd = "";
    ListDir(files, cwd);

    std::string line;
    while (true)
    {
        std::cout << "vpak:/" << cwd << "> ";
        if (!std::getline(std::cin, line))
            break;

        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            continue;
        line.erase(0, first);
        line.erase(line.find_last_not_of(" \t\r\n") + 1);

        if (line == "exit" || line == "quit" || line == "q")
            break;

        if (line == "ls" || line == "dir")
        {
            ListDir(files, cwd);
        }
        else if (line == "info")
        {
            std::cout << "Archive:      " << pakPath << "\n"
                      << "Version:      " << header.version << "\n"
                      << "Priority:     " << header.priority << "\n"
                      << "Files:        " << header.fileCount << "\n"
                      << "Total Size:   " << FormatSize(totalOrig) << " (Compressed: " << FormatSize(totalComp) << ")\n";
            if (!dependencies.empty())
            {
                std::cout << "Dependencies:\n";
                for (const auto &d : dependencies)
                    std::cout << "  -> " << d << "\n";
            }
        }
        else if (line.rfind("cd", 0) == 0 && (line.size() == 2 || line[2] == ' '))
        {
            std::string arg = (line.size() > 3) ? line.substr(3) : "";
            size_t aStart = arg.find_first_not_of(" \t");
            arg = (aStart == std::string::npos) ? "" : arg.substr(aStart);

            std::string nextDir = ResolvePath(cwd, arg);
            if (DirExists(files, nextDir))
            {
                cwd = nextDir;
                ListDir(files, cwd);
            }
            else
            {
                std::cout << "Folder is not found: /" << nextDir << "\n";
            }
        }
        else if (line.rfind("find ", 0) == 0)
        {
            std::string query = line.substr(5);
            int found = 0;
            for (const auto &f : files)
            {
                if (f.fullPath.find(query) != std::string::npos)
                {
                    std::cout << "  /" << f.fullPath << " (" << FormatSize(f.origSize) << ")\n";
                    found++;
                }
            }
            std::cout << "Founded: " << found << "\n";
        }
        else if (line == "help")
        {
            std::cout << "  ls                 - show the contents of the current folder\n"
                      << "  cd <directory>     - go to the directory.\n"
                      << "  find <text>        - searching for files throughout the entire archive\n"
                      << "  info               - see information of the archive\n"
                      << "  exit / q           - exit from program\n";
        }
        else
        {
            std::cout << "Unknown command. use 'help'.\n";
        }
    }

    return 0;
}
