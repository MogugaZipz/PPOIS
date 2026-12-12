#include "registry/RestaurantRegistry.h"

#include "error/InvalidDataException.h"
#include "value/GeoPoint.h"
#include <algorithm>

namespace delivery
{

void RestaurantRegistry::registerRestaurant(std::shared_ptr<Restaurant> restaurant)
{
    if (restaurant == nullptr)
    {
        throw InvalidDataException("Ресторан не задан");
    }
    if (findByName(restaurant->name()) != nullptr)
    {
        throw InvalidDataException("Ресторан с таким названием уже зарегистрирован");
    }
    restaurants_.push_back(std::move(restaurant));
}

std::shared_ptr<Restaurant> RestaurantRegistry::findByName(const std::string& name) const
{
    const auto position = std::find_if(restaurants_.begin(), restaurants_.end(),
        [&name](const std::shared_ptr<Restaurant>& restaurant) {
            return restaurant->name() == name;
        });
    if (position == restaurants_.end())
    {
        return nullptr;
    }
    return *position;
}

std::vector<std::shared_ptr<Restaurant>> RestaurantRegistry::deliveringTo(const GeoPoint& point) const
{
    std::vector<std::shared_ptr<Restaurant>> result;
    for (const std::shared_ptr<Restaurant>& restaurant : restaurants_)
    {
        if (restaurant->deliversTo(point))
        {
            result.push_back(restaurant);
        }
    }
    return result;
}

const std::vector<std::shared_ptr<Restaurant>>& RestaurantRegistry::restaurants() const
{
    return restaurants_;
}

std::size_t RestaurantRegistry::size() const
{
    return restaurants_.size();
}

void RestaurantRegistry::clear()
{
    restaurants_.clear();
}

}
