#include "service/SearchService.h"

#include "value/GeoPoint.h"

namespace delivery
{

SearchService::SearchService(const RestaurantRegistry& restaurants)
    : restaurants_(restaurants),
      queryCount_(0)
{
}

std::vector<std::shared_ptr<Restaurant>> SearchService::restaurantsDeliveringTo(
    const GeoPoint& point) const
{
    queryCount_ += 1;
    return restaurants_.deliveringTo(point);
}

std::vector<std::pair<std::shared_ptr<Restaurant>, const Dish*>> SearchService::findDishesByName(
    const std::string& dishName) const
{
    queryCount_ += 1;
    std::vector<std::pair<std::shared_ptr<Restaurant>, const Dish*>> result;
    for (const std::shared_ptr<Restaurant>& restaurant : restaurants_.restaurants())
    {
        for (const MenuItem& item : restaurant->menu().items())
        {
            if (item.dish().name().find(dishName) != std::string::npos)
            {
                result.emplace_back(restaurant, &item.dish());
            }
        }
    }
    return result;
}

std::vector<const Dish*> SearchService::dishesCheaperThan(const Restaurant& restaurant,
                                                          const Money& maxPrice) const
{
    queryCount_ += 1;
    std::vector<const Dish*> result;
    for (const MenuItem& item : restaurant.menu().items())
    {
        if (item.isAvailable() && item.price() < maxPrice)
        {
            result.push_back(&item.dish());
        }
    }
    return result;
}

std::vector<const Dish*> SearchService::vegetarianDishes(const Restaurant& restaurant) const
{
    queryCount_ += 1;
    std::vector<const Dish*> result;
    for (const MenuItem& item : restaurant.menu().items())
    {
        if (item.isAvailable() && item.dish().isVegetarian())
        {
            result.push_back(&item.dish());
        }
    }
    return result;
}

std::vector<const Dish*> SearchService::dishesSafeForAllergies(const Restaurant& restaurant,
                                                               const AllergenInfo& allergies) const
{
    queryCount_ += 1;
    std::vector<const Dish*> result;
    for (const MenuItem& item : restaurant.menu().items())
    {
        if (item.isAvailable() && !item.dish().allergens().conflictsWith(allergies))
        {
            result.push_back(&item.dish());
        }
    }
    return result;
}

int SearchService::queryCount() const
{
    return queryCount_;
}

}
