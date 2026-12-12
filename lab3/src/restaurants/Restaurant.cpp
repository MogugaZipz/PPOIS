#include "restaurants/Restaurant.h"

#include <utility>

#include "error/InvalidDataException.h"
#include "error/OutOfDeliveryZoneException.h"

namespace delivery
{

Restaurant::Restaurant(std::string name, Address address, GeoPoint location, WorkingHours hours)
    : name_(std::move(name)),
      address_(std::move(address)),
      location_(location),
      hours_(hours),
      status_(RestaurantStatus::Paused),
      menu_(),
      combos_(),
      zones_(),
      kitchen_(),
      reviews_(),
      rating_()
{
    if (name_.empty())
    {
        throw InvalidDataException("Название ресторана не может быть пустым");
    }
}

const std::string& Restaurant::name() const
{
    return name_;
}

const Address& Restaurant::address() const
{
    return address_;
}

const GeoPoint& Restaurant::location() const
{
    return location_;
}

const WorkingHours& Restaurant::hours() const
{
    return hours_;
}

RestaurantStatus Restaurant::status() const
{
    return status_;
}

void Restaurant::setStatus(RestaurantStatus status)
{
    status_ = status;
}

void Restaurant::open()
{
    status_ = RestaurantStatus::Open;
}

void Restaurant::pause()
{
    status_ = RestaurantStatus::Paused;
}

bool Restaurant::isOpenAt(int dayOfWeek, int minutes) const
{
    return status_ == RestaurantStatus::Open && hours_.isOpenAt(dayOfWeek, minutes);
}

void Restaurant::addDish(const Dish& dish)
{
    menu_.addDish(dish);
}

void Restaurant::removeDish(const std::string& dishName)
{
    menu_.removeDish(dishName);
}

const Menu& Restaurant::menu() const
{
    return menu_;
}

Menu& Restaurant::menu()
{
    return menu_;
}

void Restaurant::addCombo(const ComboOffer& offer)
{
    combos_.push_back(offer);
}

const std::vector<ComboOffer>& Restaurant::combos() const
{
    return combos_;
}

void Restaurant::addZone(const DeliveryZone& zone)
{
    for (const DeliveryZone& current : zones_)
    {
        if (current.name() == zone.name())
        {
            throw InvalidDataException("Зона с таким названием уже есть");
        }
    }
    zones_.push_back(zone);
}

const std::vector<DeliveryZone>& Restaurant::zones() const
{
    return zones_;
}

Money Restaurant::deliveryFeeFor(const GeoPoint& point) const
{
    for (const DeliveryZone& zone : zones_)
    {
        if (zone.contains(point))
        {
            return zone.fee();
        }
    }
    throw OutOfDeliveryZoneException("Точка доставки вне зон ресторана «" + name_ + "»");
}

bool Restaurant::deliversTo(const GeoPoint& point) const
{
    for (const DeliveryZone& zone : zones_)
    {
        if (zone.contains(point))
        {
            return true;
        }
    }
    return false;
}

Kitchen& Restaurant::kitchen()
{
    return kitchen_;
}

const Kitchen& Restaurant::kitchen() const
{
    return kitchen_;
}

void Restaurant::addReview(const Review& review)
{
    reviews_.push_back(review);
    rating_.addVote(review.stars());
}

const std::vector<Review>& Restaurant::reviews() const
{
    return reviews_;
}

const Rating& Restaurant::rating() const
{
    return rating_;
}

bool Restaurant::operator==(const Restaurant& other) const
{
    return name_ == other.name_ && address_ == other.address_;
}

bool Restaurant::operator!=(const Restaurant& other) const
{
    return !(*this == other);
}

}
