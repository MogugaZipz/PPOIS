#include "people/Courier.h"

#include <utility>

#include "error/InvalidDataException.h"
#include "value/GeoPoint.h"

namespace delivery
{

Courier::Courier(std::string name, ContactInfo contact, Vehicle vehicle, double maxDistanceKm)
    : name_(std::move(name)),
      contact_(std::move(contact)),
      vehicle_(std::move(vehicle)),
      maxDistanceKm_(maxDistanceKm),
      status_(CourierStatus::Offline),
      earnings_(),
      completedDeliveries_(0),
      rating_()
{
    if (name_.empty())
    {
        throw InvalidDataException("Имя курьера не может быть пустым");
    }
    if (maxDistanceKm_ <= 0.0)
    {
        throw InvalidDataException("Радиус работы курьера должен быть положительным");
    }
}

const std::string& Courier::name() const
{
    return name_;
}

const ContactInfo& Courier::contact() const
{
    return contact_;
}

const Vehicle& Courier::vehicle() const
{
    return vehicle_;
}

double Courier::maxDistanceKm() const
{
    return maxDistanceKm_;
}

CourierStatus Courier::status() const
{
    return status_;
}

void Courier::setStatus(CourierStatus status)
{
    status_ = status;
}

bool Courier::canServe(const GeoPoint& pickup, const GeoPoint& drop, double orderWeightKg) const
{
    if (status_ != CourierStatus::Available)
    {
        return false;
    }
    if (!vehicle_.canCarry(orderWeightKg))
    {
        return false;
    }
    return pickup.distanceTo(drop) <= maxDistanceKm_;
}

void Courier::assignToDelivery()
{
    if (status_ != CourierStatus::Available)
    {
        throw InvalidDataException("Курьер не свободен");
    }
    status_ = CourierStatus::Delivering;
}

void Courier::completeDelivery(Money payment)
{
    if (status_ != CourierStatus::Delivering)
    {
        throw InvalidDataException("Курьер не на доставке");
    }
    status_ = CourierStatus::Available;
    earnings_ = earnings_.plus(payment);
    completedDeliveries_ += 1;
}

const Money& Courier::earnings() const
{
    return earnings_;
}

int Courier::completedDeliveries() const
{
    return completedDeliveries_;
}

void Courier::addRating(int stars)
{
    rating_.addVote(stars);
}

const Rating& Courier::rating() const
{
    return rating_;
}

bool Courier::operator==(const Courier& other) const
{
    return name_ == other.name_ && contact_ == other.contact_;
}

bool Courier::operator!=(const Courier& other) const
{
    return !(*this == other);
}

}
