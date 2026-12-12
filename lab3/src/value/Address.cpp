#include "value/Address.h"

#include <ostream>
#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

std::string requireNonEmpty(const std::string& value, const char* field)
{
    if (value.empty())
    {
        throw InvalidDataException("Поле адреса не может быть пустым");
    }
    return value;
}

} // namespace

Address::Address(std::string city, std::string street, std::string house, int apartment)
    : city_(requireNonEmpty(std::move(city), "город")),
      street_(requireNonEmpty(std::move(street), "улица")),
      house_(requireNonEmpty(std::move(house), "дом")),
      apartment_(apartment)
{
}

const std::string& Address::city() const
{
    return city_;
}

const std::string& Address::street() const
{
    return street_;
}

const std::string& Address::house() const
{
    return house_;
}

int Address::apartment() const
{
    return apartment_;
}

bool Address::hasApartment() const
{
    return apartment_ > 0;
}

bool Address::operator==(const Address& other) const
{
    return city_ == other.city_ && street_ == other.street_ && house_ == other.house_
        && apartment_ == other.apartment_;
}

bool Address::operator!=(const Address& other) const
{
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Address& address)
{
    os << address.city_ << ", " << address.street_ << ", " << address.house_;
    if (address.hasApartment())
    {
        os << ", кв. " << address.apartment_;
    }
    return os;
}

}
