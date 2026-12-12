#include "payment/Invoice.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

Invoice::Invoice(std::string orderNumber, std::vector<OrderItem> items, Money itemsSubtotal,
                 Money discount, Money deliveryFee)
    : orderNumber_(std::move(orderNumber)),
      items_(std::move(items)),
      itemsSubtotal_(itemsSubtotal),
      discount_(discount),
      deliveryFee_(deliveryFee)
{
    if (orderNumber_.empty())
    {
        throw InvalidDataException("Номер счёта не может быть пустым");
    }
    if (items_.empty())
    {
        throw InvalidDataException("Счёт не может быть без позиций");
    }
}

const std::string& Invoice::orderNumber() const
{
    return orderNumber_;
}

const std::vector<OrderItem>& Invoice::items() const
{
    return items_;
}

const Money& Invoice::itemsSubtotal() const
{
    return itemsSubtotal_;
}

const Money& Invoice::discount() const
{
    return discount_;
}

const Money& Invoice::deliveryFee() const
{
    return deliveryFee_;
}

Money Invoice::total() const
{
    return itemsSubtotal_.minus(discount_).plus(deliveryFee_);
}

std::size_t Invoice::lineCount() const
{
    return items_.size();
}

bool Invoice::operator==(const Invoice& other) const
{
    return orderNumber_ == other.orderNumber_ && total() == other.total();
}

bool Invoice::operator!=(const Invoice& other) const
{
    return !(*this == other);
}

}
