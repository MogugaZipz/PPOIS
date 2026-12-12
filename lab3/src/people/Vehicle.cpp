#include "people/Vehicle.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

Vehicle::Vehicle(VehicleType type, double maxWeightKg, std::string plate)
    : type_(type),
      maxWeightKg_(maxWeightKg),
      plate_(std::move(plate))
{
    if (maxWeightKg_ <= 0.0)
    {
        throw InvalidDataException("Грузоподъёмность должна быть положительной");
    }
}

VehicleType Vehicle::type() const
{
    return type_;
}

double Vehicle::maxWeightKg() const
{
    return maxWeightKg_;
}

const std::string& Vehicle::plate() const
{
    return plate_;
}

bool Vehicle::canCarry(double weightKg) const
{
    return weightKg <= maxWeightKg_;
}

bool Vehicle::operator==(const Vehicle& other) const
{
    return type_ == other.type_ && plate_ == other.plate_ && maxWeightKg_ == other.maxWeightKg_;
}

bool Vehicle::operator!=(const Vehicle& other) const
{
    return !(*this == other);
}

}
