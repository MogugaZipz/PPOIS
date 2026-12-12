#include <ctime>
#include <iostream>
#include "cli/cli.h"

namespace
{
const int TM_MONTH_OFFSET = 1;
const int TM_YEAR_OFFSET = 1900;
}

int main()
{
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    Date today(local->tm_mday, local->tm_mon + TM_MONTH_OFFSET, local->tm_year + TM_YEAR_OFFSET);
    Cli cli(std::cin, std::cout, today);
    return cli.run();
}
