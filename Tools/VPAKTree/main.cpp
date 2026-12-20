#include "PakArchive.hpp"
#include "PakShell.hpp"

#include <iostream>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " <path_to_file.vpak>\n";
        return 1;
    }

    VPAKTREE::PakArchive archive;
    std::string error;
    if (!archive.Load(argv[1], error))
    {
        std::cerr << "Error: " << error << "\n";
        return 1;
    }

    VPAKTREE::PakShell shell(archive);
    shell.Run();

    return 0;
}
