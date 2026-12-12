#include <iostream>

#include "ConsoleMenu.h"

int main()
{
    delivery::ConsoleMenu menu(std::cin, std::cout);
    menu.run();
    return 0;
}
