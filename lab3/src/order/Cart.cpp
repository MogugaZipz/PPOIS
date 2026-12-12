#include "order/Cart.h"

#include "error/DishNotFoundException.h"
#include "error/InvalidDataException.h"
#include <numeric>

namespace delivery
{

Cart::Cart()
    : items_()
{
}

void Cart::addItem(const Dish& dish, int quantity)
{
    if (quantity <= 0)
    {
        throw InvalidDataException("Количество должно быть не меньше единицы");
    }
    for (OrderItem& item : items_)
    {
        if (item.dish().name() == dish.name())
        {
            item = OrderItem(item.dish(), item.quantity() + quantity, item.comment());
            return;
        }
    }
    items_.push_back(OrderItem(dish, quantity, std::string()));
}

void Cart::removeItem(const std::string& dishName)
{
    for (std::size_t index = 0; index < items_.size(); ++index)
    {
        if (items_[index].dish().name() == dishName)
        {
            items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
            return;
        }
    }
    throw DishNotFoundException("Блюда «" + dishName + "» нет в корзине");
}

void Cart::setQuantity(const std::string& dishName, int quantity)
{
    OrderItem* item = findItem(dishName);
    if (item == nullptr)
    {
        throw DishNotFoundException("Блюда «" + dishName + "» нет в корзине");
    }
    if (quantity <= 0)
    {
        throw InvalidDataException("Количество должно быть не меньше единицы");
    }
    *item = OrderItem(item->dish(), quantity, item->comment());
}

void Cart::clear()
{
    items_.clear();
}

bool Cart::isEmpty() const
{
    return items_.empty();
}

std::size_t Cart::size() const
{
    return items_.size();
}

const std::vector<OrderItem>& Cart::items() const
{
    return items_;
}

Money Cart::itemsTotal() const
{
    return std::accumulate(items_.begin(), items_.end(), Money(),
                           [](const Money& total, const OrderItem& item) {
                               return total.plus(item.subtotal());
                           });
}

double Cart::totalWeightGrams() const
{
        return std::accumulate(items_.begin(), items_.end(), 0.0,
                           [](double total, const OrderItem& item) {
                               return total + item.totalWeightGrams();
                           });
}

AllergenInfo Cart::collectAllergens() const
{
    AllergenInfo result;
    for (const OrderItem& item : items_)
    {
        for (Allergen allergen : item.dish().allergens().allergens())
        {
            result.add(allergen);
        }
    }
    return result;
}

const OrderItem* Cart::findItem(const std::string& dishName) const
{
    for (const OrderItem& item : items_)
    {
        if (item.dish().name() == dishName)
        {
            return &item;
        }
    }
    return nullptr;
}

OrderItem* Cart::findItem(const std::string& dishName)
{
    for (OrderItem& item : items_)
    {
        if (item.dish().name() == dishName)
        {
            return &item;
        }
    }
    return nullptr;
}

}
