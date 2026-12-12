#include "menu/MenuItem.h"

#include <utility>

namespace delivery
{

MenuItem::MenuItem(Dish dish)
    : dish_(std::move(dish)),
      available_(true)
{
}

const Dish& MenuItem::dish() const
{
    return dish_;
}

const Money& MenuItem::price() const
{
    return dish_.price();
}

bool MenuItem::isAvailable() const
{
    return available_;
}

void MenuItem::setAvailable(bool available)
{
    available_ = available;
}

void MenuItem::markSoldOut()
{
    available_ = false;
}

bool MenuItem::operator==(const MenuItem& other) const
{
    return dish_ == other.dish_ && available_ == other.available_;
}

bool MenuItem::operator!=(const MenuItem& other) const
{
    return !(*this == other);
}

}
