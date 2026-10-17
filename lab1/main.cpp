#include <iostream>
#include "Cli/cli.h"

int main(int argc, char* argv[])
{
    Cli cli(std::cin, std::cout, std::cerr);
    return cli.run(argc, argv);
}
