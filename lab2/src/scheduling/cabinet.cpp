#include "scheduling/scheduling.h"

Cabinet::Cabinet(const std::string& number, int floor, CabinetType type): number(number), floor(floor), type(type)
{
}

bool Cabinet::is_for_consultation() const
{
    return type == CabinetType::CONSULTATION;
}
