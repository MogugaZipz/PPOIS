#include "menu/ComboOffer.h"

#include <algorithm>
#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMinDiscountPercent = 1;
constexpr int kMaxDiscountPercent = 50;

} // namespace

ComboOffer::ComboOffer(std::string name, int discountPercent)
    : name_(std::move(name)),
      discountPercent_(discountPercent),
      dishes_()
{
    if (name_.empty())
    {
        throw InvalidDataException("Название комбо не может быть пустым");
    }
    if (discountPercent_ < kMinDiscountPercent || discountPercent_ > kMaxDiscountPercent)
    {
        throw InvalidDataException("Скидка комбо должна быть от 1 до 50 процентов");
    }
}

void ComboOffer::addDish(const Dish& dish)
{
    dishes_.push_back(dish);
}

const std::string& ComboOffer::name() const
{
    return name_;
}

int ComboOffer::discountPercent() const
{
    return discountPercent_;
}

const std::vector<Dish>& ComboOffer::dishes() const
{
    return dishes_;
}

std::size_t ComboOffer::dishCount() const
{
    return dishes_.size();
}

bool ComboOffer::containsDish(const std::string& dishName) const
{
    return std::any_of(dishes_.begin(), dishes_.end(),
                       [&dishName](const Dish& dish) { return dish.name() == dishName; });
}

bool ComboOffer::operator==(const ComboOffer& other) const
{
    return name_ == other.name_ && discountPercent_ == other.discountPercent_;
}

bool ComboOffer::operator!=(const ComboOffer& other) const
{
    return !(*this == other);
}

Money ComboOffer::totalPrice() const
{
    if (dishes_.empty())
    {
        throw InvalidDataException("Комбо не содержит блюд");
    }
    Money total = dishes_.front().price();
    for (std::size_t index = 1; index < dishes_.size(); ++index)
    {
        total = total.plus(dishes_[index].price());
    }
    return total.minus(total.percentOf(discountPercent_));
}

}
