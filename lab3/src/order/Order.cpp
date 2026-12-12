#include "order/Order.h"

#include <numeric>
#include <utility>

#include "error/InvalidDataException.h"
#include "error/OrderStatusConflictException.h"

namespace delivery
{

Order::Order(std::string number, std::shared_ptr<Customer> customer,
             std::shared_ptr<Restaurant> restaurant, std::vector<OrderItem> items,
             Address deliveryAddress, GeoPoint deliveryPoint, TimeInterval deliveryWindow,
             int placedAtMinute)
    : number_(std::move(number)),
      customer_(std::move(customer)),
      restaurant_(std::move(restaurant)),
      items_(std::move(items)),
      deliveryAddress_(std::move(deliveryAddress)),
      deliveryPoint_(deliveryPoint),
      deliveryWindow_(deliveryWindow),
      placedAtMinute_(placedAtMinute),
      status_(OrderStatus::New),
      history_(),
      courier_(),
      deliveryFee_(),
      discountPercent_(0)
{
    if (number_.empty())
    {
        throw InvalidDataException("Номер заказа не может быть пустым");
    }
    if (items_.empty())
    {
        throw InvalidDataException("Заказ не может быть без позиций");
    }
    if (customer_ == nullptr || restaurant_ == nullptr)
    {
        throw InvalidDataException("Заказу нужны клиент и ресторан");
    }
    history_.record(OrderStatus::New, OrderStatus::New, placedAtMinute_);
}

const std::string& Order::number() const
{
    return number_;
}

const Customer& Order::customer() const
{
    return *customer_;
}

const std::shared_ptr<Customer>& Order::customerPtr() const
{
    return customer_;
}

const Restaurant& Order::restaurant() const
{
    return *restaurant_;
}

const std::shared_ptr<Restaurant>& Order::restaurantPtr() const
{
    return restaurant_;
}

const std::vector<OrderItem>& Order::items() const
{
    return items_;
}

const Address& Order::deliveryAddress() const
{
    return deliveryAddress_;
}

const GeoPoint& Order::deliveryPoint() const
{
    return deliveryPoint_;
}

const TimeInterval& Order::deliveryWindow() const
{
    return deliveryWindow_;
}

int Order::placedAtMinute() const
{
    return placedAtMinute_;
}

OrderStatus Order::status() const
{
    return status_;
}

const OrderHistory& Order::history() const
{
    return history_;
}

bool Order::isTransitionAllowed(OrderStatus target) const
{
    switch (status_)
    {
    case OrderStatus::New:
        return target == OrderStatus::Confirmed || target == OrderStatus::Cancelled;
    case OrderStatus::Confirmed:
        return target == OrderStatus::Cooking || target == OrderStatus::Cancelled;
    case OrderStatus::Cooking:
        return target == OrderStatus::Ready;
    case OrderStatus::Ready:
        return target == OrderStatus::Assigned;
    case OrderStatus::Assigned:
        return target == OrderStatus::PickedUp;
    case OrderStatus::PickedUp:
        return target == OrderStatus::Delivered;
    case OrderStatus::Delivered:
    case OrderStatus::Cancelled:
        return false;
    }
    return false;
}

void Order::changeStatus(OrderStatus target, int atMinute)
{
    if (!isTransitionAllowed(target))
    {
        throw OrderStatusConflictException("Недопустимый переход статуса заказа «" + number_ + "»");
    }
    history_.record(status_, target, atMinute);
    status_ = target;
}

void Order::cancel(int atMinute)
{
    changeStatus(OrderStatus::Cancelled, atMinute);
}

void Order::assignCourier(std::shared_ptr<Courier> courier, int atMinute)
{
    if (status_ != OrderStatus::Ready)
    {
        throw OrderStatusConflictException("Курьера можно назначить только готовому заказу");
    }
    changeStatus(OrderStatus::Assigned, atMinute);
    courier_ = std::move(courier);
}

const std::shared_ptr<Courier>& Order::courierPtr() const
{
    return courier_;
}

bool Order::hasCourier() const
{
    return courier_ != nullptr;
}

void Order::setDeliveryFee(Money fee)
{
    deliveryFee_ = fee;
}

const Money& Order::deliveryFee() const
{
    return deliveryFee_;
}

void Order::applyDiscount(int discountPercent)
{
    if (discountPercent < 0 || discountPercent > 100)
    {
        throw InvalidDataException("Процент скидки должен быть от 0 до 100");
    }
    discountPercent_ = discountPercent;
}

int Order::discountPercent() const
{
    return discountPercent_;
}

Money Order::itemsTotal() const
{
    return std::accumulate(items_.begin(), items_.end(), Money(),
                           [](const Money& total, const OrderItem& item) {
                               return total.plus(item.subtotal());
                           });
}

Money Order::discountAmount() const
{
    return itemsTotal().percentOf(discountPercent_);
}

Money Order::total() const
{
    return itemsTotal().minus(discountAmount()).plus(deliveryFee_);
}

double Order::totalWeightGrams() const
{
        return std::accumulate(items_.begin(), items_.end(), 0.0,
                           [](double total, const OrderItem& item) {
                               return total + item.totalWeightGrams();
                           });
}

bool Order::operator==(const Order& other) const
{
    return number_ == other.number_;
}

bool Order::operator!=(const Order& other) const
{
    return !(*this == other);
}

}
