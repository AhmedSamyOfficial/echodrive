#include "game.hpp"

#include <cstring>
#include <iostream>

namespace
{
    const char* const kVersion = "0.9.0";

    void printUsage(const char* program)
    {
        std::cout << "EchoDrive " << kVersion << " — accessible driving simulation\n\n"
                  << "Usage: " << program << " [--version | --help]\n\n"
                  << "Run with no arguments to start the game.\n"
                  << "  --version   print the version and exit\n"
                  << "  --help      print this message and exit\n";
    }
}

int main(int argc, char** argv)
{
    for (int index = 1; index < argc; ++index)
    {
        if (std::strcmp(argv[index], "--version") == 0)
        {
            std::cout << "EchoDrive " << kVersion << "\n";
            return 0;
        }
        if (std::strcmp(argv[index], "--help") == 0 || std::strcmp(argv[index], "-h") == 0)
        {
            printUsage(argv[0]);
            return 0;
        }
    }

    echodrive::Game game;
    game.run();
    return 0;
}
