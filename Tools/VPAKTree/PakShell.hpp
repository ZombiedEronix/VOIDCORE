#pragma once

#include "PakArchive.hpp"
#include <string>

namespace VPAKTREE
{
    class PakShell
    {
    public:
        explicit PakShell(const PakArchive &archive);
        void Run();

    private:
        void PrintCurrentDir() const;
        void CmdInfo() const;
        void CmdCd(const std::string &arg);
        void CmdFind(const std::string &query) const;
        void CmdHelp() const;

        const PakArchive &m_archive;
        std::string m_cwd;
    };
}
