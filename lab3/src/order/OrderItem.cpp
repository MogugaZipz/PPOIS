#include "order/OrderItem.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

OrderItem::OrderItem(Dish dish, int quantity, std::string comment)
    : dish_(std::move(dish)),
      quantity_(quantity),
      comment_(std::move(comment))
{
    if (quantity_ <= 0)
    {
        throw InvalidDataException("Количество позиций должно быть не меньше единицы");
    }
}

const Dish& OrderItem::dish() const
{
    return dish_;
}

int OrderItem::quantity() const
{
    return quantity_;
}

const std::string& OrderItem::comment() const
{
    return comment_;
}

bool OrderItem::hasComment() const
{
    return !comment_.empty();
}

Money OrderItem::subtotal() const
{
    Money total = dish_.price();
    for (int index = 1; index < quantity_; ++index)
    {
        total = total.plus(dish_.price());
    }
    return total;
}

double OrderItem::totalWeightGrams() const
{
    return dish_.weightGrams() * quantity_;
}

bool OrderItem::operator==(const OrderItem& other) const
{
    return dish_ == other.dish_ && quantity_ == other.quantity_ && comment_ == other.comment_;
}

bool OrderItem::operator!=(const OrderItem& other) const
{
    return !(*this == other);
}

}
