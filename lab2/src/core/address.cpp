#include "core/core.h"
#include "exceptions.h"

Address::Address(const std::string& street, const std::string& house, int apartment):
    street(street), house(house), apartment(apartment)
{
    if (street.empty() || house.empty() || apartment < config::NO_APARTMENT)
    {
        throw InvalidDataException("Некорректный адрес");
    }
}

bool Address::is_on_street(const std::string& street_name) const
{
    return street == street_name;
}

std::string Address::to_string() const
{
    std::string result = street + ", " + house;
    if (apartment != config::NO_APARTMENT)
    {
        result += ", кв. " + std::to_string(apartment);
    }
    return result;
}
