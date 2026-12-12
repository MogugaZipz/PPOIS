#include "menu/Menu.h"

#include <algorithm>

#include "error/DishNotFoundException.h"
#include "error/InvalidDataException.h"

namespace delivery
{

void Menu::addDish(const Dish& dish)
{
    if (containsDish(dish.name()))
    {
        throw InvalidDataException("Блюдо уже есть в меню");
    }
    items_.push_back(MenuItem(dish));
}

void Menu::removeDish(const std::string& name)
{
    const auto position = std::find_if(items_.begin(), items_.end(),
        [&name](const MenuItem& item) { return item.dish().name() == name; });
    if (position == items_.end())
    {
        throw DishNotFoundException("Блюда «" + name + "» нет в меню");
    }
    items_.erase(position);
}

MenuItem* Menu::findItem(const std::string& name)
{
    const auto position = findIterator(name);
    if (position == items_.end())
    {
        return nullptr;
    }
    return &*position;
}

const MenuItem* Menu::findItem(const std::string& name) const
{
    const auto position = findIterator(name);
    if (position == items_.end())
    {
        return nullptr;
    }
    return &*position;
}

bool Menu::containsDish(const std::string& name) const
{
    return findIterator(name) != items_.end();
}

std::vector<const MenuItem*> Menu::itemsByCategory(DishCategory category) const
{
    std::vector<const MenuItem*> result;
    for (const MenuItem& item : items_)
    {
        if (item.dish().category() == category)
        {
            result.push_back(&item);
        }
    }
    return result;
}

std::vector<const MenuItem*> Menu::availableItems() const
{
    std::vector<const MenuItem*> result;
    for (const MenuItem& item : items_)
    {
        if (item.isAvailable())
        {
            result.push_back(&item);
        }
    }
    return result;
}

std::size_t Menu::size() const
{
    return items_.size();
}

bool Menu::isEmpty() const
{
    return items_.empty();
}

int Menu::availableCount() const
{
    const auto count = std::count_if(items_.begin(), items_.end(),
                                     [](const MenuItem& item) { return item.isAvailable(); });
    return static_cast<int>(count);
}

const std::vector<MenuItem>& Menu::items() const
{
    return items_;
}

std::vector<MenuItem>::const_iterator Menu::findIterator(const std::string& name) const
{
    return std::find_if(items_.begin(), items_.end(),
        [&name](const MenuItem& item) { return item.dish().name() == name; });
}

std::vector<MenuItem>::iterator Menu::findIterator(const std::string& name)
{
    return std::find_if(items_.begin(), items_.end(),
        [&name](const MenuItem& item) { return item.dish().name() == name; });
}

}
