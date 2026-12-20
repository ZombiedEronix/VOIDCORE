#include "PakShell.hpp"
#include "PathUtils.hpp"

#include <iostream>
#include <iomanip>

namespace VPAKTREE
{
    PakShell::PakShell(const PakArchive &archive)
        : m_archive(archive)
    {
    }

    void PakShell::Run()
    {
        std::cout << "=== VPAKTREE: " << m_archive.GetPath() << " ===\n"
                  << "Files: " << m_archive.GetFileCount()
                  << " | Priority: " << m_archive.GetPriority()
                  << " | Size: " << PathUtils::FormatSize(m_archive.GetTotalOrigSize())
                  << " -> " << PathUtils::FormatSize(m_archive.GetTotalCompSize()) << "\n"
                  << "Команды: ls, cd <dir>, cd .., cd /, find <text>, info, exit\n";

        PrintCurrentDir();

        std::string line;
        while (true)
        {
            std::cout << "vpak:/" << m_cwd << "> ";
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
                PrintCurrentDir();
            }
            else if (line == "info")
            {
                CmdInfo();
            }
            else if (line.rfind("cd", 0) == 0 && (line.size() == 2 || line[2] == ' '))
            {
                std::string arg = (line.size() > 3) ? line.substr(3) : "";
                size_t aStart = arg.find_first_not_of(" \t");
                arg = (aStart == std::string::npos) ? "" : arg.substr(aStart);
                CmdCd(arg);
            }
            else if (line.rfind("find ", 0) == 0)
            {
                CmdFind(line.substr(5));
            }
            else if (line == "help")
            {
                CmdHelp();
            }
            else
            {
                std::cout << "Unknown command. Use 'help'.\n";
            }
        }
    }

    void PakShell::PrintCurrentDir() const
    {
        DirListing listing = m_archive.ListDirectory(m_cwd);

        std::cout << "\n"
                  << std::left
                  << std::setw(38) << "Name"
                  << std::setw(12) << "Orig"
                  << std::setw(12) << "Comp"
                  << std::setw(8) << "LZ4"
                  << "Hash\n";
        std::cout << std::string(86, '-') << "\n";

        if (!m_cwd.empty())
        {
            std::cout << std::left << std::setw(38) << "../"
                      << std::setw(12) << "<DIR>" << "\n";
        }

        for (const auto &d : listing.subdirs)
        {
            std::cout << std::left << std::setw(38) << (d + "/")
                      << std::setw(12) << "<DIR>" << "\n";
        }

        for (const auto *f : listing.files)
        {
            size_t slash = f->fullPath.find_last_of('/');
            std::string fileName = (slash == std::string::npos) ? f->fullPath : f->fullPath.substr(slash + 1);

            std::cout << std::left
                      << std::setw(38) << fileName
                      << std::setw(12) << PathUtils::FormatSize(f->origSize)
                      << std::setw(12) << PathUtils::FormatSize(f->compSize)
                      << std::setw(8) << (f->lz4 ? "YES" : "NO")
                      << "0x" << std::hex << f->hash << std::dec << "\n";
        }

        std::cout << std::string(86, '-') << "\n";
        std::cout << "Папок: " << listing.subdirs.size() << " | Файлов: " << listing.files.size() << "\n\n";
    }

    void PakShell::CmdInfo() const
    {
        std::cout << "Archive:      " << m_archive.GetPath() << "\n"
                  << "Version:      " << m_archive.GetVersion() << "\n"
                  << "Priority:     " << m_archive.GetPriority() << "\n"
                  << "Files:        " << m_archive.GetFileCount() << "\n"
                  << "Total Size:   " << PathUtils::FormatSize(m_archive.GetTotalOrigSize())
                  << " (Compressed: " << PathUtils::FormatSize(m_archive.GetTotalCompSize()) << ")\n";

        const auto &deps = m_archive.GetDependencies();
        if (!deps.empty())
        {
            std::cout << "Dependencies:\n";
            for (const auto &d : deps)
                std::cout << "  -> " << d << "\n";
        }
    }

    void PakShell::CmdCd(const std::string &arg)
    {
        std::string nextDir = PathUtils::ResolvePath(m_cwd, arg);
        if (m_archive.DirExists(nextDir))
        {
            m_cwd = nextDir;
            PrintCurrentDir();
        }
        else
        {
            std::cout << "Folder not found: /" << nextDir << "\n";
        }
    }

    void PakShell::CmdFind(const std::string &query) const
    {
        auto matches = m_archive.FindFiles(query);
        for (const auto *f : matches)
        {
            std::cout << "  /" << f->fullPath << " (" << PathUtils::FormatSize(f->origSize) << ")\n";
        }
        std::cout << "Found: " << matches.size() << "\n";
    }

    void PakShell::CmdHelp() const
    {
        std::cout << "  ls                 - show the contents of the current folder\n"
                  << "  cd <directory>     - go to the directory\n"
                  << "  find <text>        - search for files throughout the archive\n"
                  << "  info               - show archive information\n"
                  << "  exit / q           - exit program\n";
    }
}
