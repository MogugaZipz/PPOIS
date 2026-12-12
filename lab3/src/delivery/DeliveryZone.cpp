#include "delivery/DeliveryZone.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

DeliveryZone::DeliveryZone(std::string name, GeoPoint center, double radiusKm, Money fee)
    : name_(std::move(name)),
      center_(center),
      radiusKm_(radiusKm),
      fee_(fee)
{
    if (name_.empty())
    {
        throw InvalidDataException("Название зоны доставки не может быть пустым");
    }
    if (radiusKm_ <= 0.0)
    {
        throw InvalidDataException("Радиус зоны должен быть положительным");
    }
}

const std::string& DeliveryZone::name() const
{
    return name_;
}

const GeoPoint& DeliveryZone::center() const
{
    return center_;
}

double DeliveryZone::radiusKm() const
{
    return radiusKm_;
}

const Money& DeliveryZone::fee() const
{
    return fee_;
}

bool DeliveryZone::contains(const GeoPoint& point) const
{
    return center_.distanceTo(point) <= radiusKm_;
}

bool DeliveryZone::operator==(const DeliveryZone& other) const
{
    return name_ == other.name_ && radiusKm_ == other.radiusKm_ && fee_ == other.fee_;
}

bool DeliveryZone::operator!=(const DeliveryZone& other) const
{
    return !(*this == other);
}

}
