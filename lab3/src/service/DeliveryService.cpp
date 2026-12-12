#include "service/DeliveryService.h"

#include "error/NoAvailableCourierException.h"
#include "error/OrderNotFoundException.h"
#include "order/OrderStatus.h"

namespace delivery
{

DeliveryService::DeliveryService(CourierRegistry& couriers, int payoutPercent,
                                 Money minimumPayout)
    : couriers_(couriers),
      payoutPercent_(payoutPercent),
      minimumPayout_(minimumPayout),
      assignments_(),
      routes_(),
      tracking_(),
      completedCount_(0)
{
}

void DeliveryService::assignCourier(const std::shared_ptr<Order>& order, int atMinute)
{
    const double weightKg = order->totalWeightGrams() / 1000.0;
    for (const std::shared_ptr<Courier>& courier : couriers_.availableCouriers())
    {
        if (!courier->canServe(order->restaurant().location(), order->deliveryPoint(), weightKg))
        {
            continue;
        }
        order->assignCourier(courier, atMinute);
        courier->assignToDelivery();
        assignments_.emplace(order->number(),
                              CourierAssignment(order->number(), courier, payoutPercent_,
                                                minimumPayout_));
        routes_.emplace(order->number(), DeliveryRoute(order->number(),
            {DeliveryStop(order->restaurant().location(), atMinute),
             DeliveryStop(order->deliveryPoint(), atMinute + 30)}));
        tracking_.emplace(order->number(), DeliveryTracking(order->number()));
        tracking_.at(order->number()).addEvent("Заказ передан курьеру", atMinute);
        return;
    }
    throw NoAvailableCourierException("Нет свободного курьера для заказа «" + order->number() + "»");
}

void DeliveryService::pickup(const std::shared_ptr<Order>& order, int atMinute)
{
    order->changeStatus(OrderStatus::PickedUp, atMinute);
    tracking_.at(order->number()).addEvent("Курьер забрал заказ", atMinute);
}

void DeliveryService::deliver(const std::shared_ptr<Order>& order, int atMinute)
{
    order->changeStatus(OrderStatus::Delivered, atMinute);
    CourierAssignment& assignment = assignments_.at(order->number());
    assignment.complete(order->total());
    order->customerPtr()->recordCompletedOrder();
    tracking_.at(order->number()).addEvent("Заказ доставлен", atMinute);
    completedCount_ += 1;
}

const DeliveryRoute& DeliveryService::routeFor(const Order& order) const
{
    const auto position = routes_.find(order.number());
    if (position == routes_.end())
    {
        throw OrderNotFoundException("Маршрут для заказа не найден");
    }
    return position->second;
}

const DeliveryTracking& DeliveryService::trackingFor(const Order& order) const
{
    const auto position = tracking_.find(order.number());
    if (position == tracking_.end())
    {
        throw OrderNotFoundException("Отслеживание для заказа не найдено");
    }
    return position->second;
}

const CourierAssignment& DeliveryService::assignmentFor(const std::string& orderNumber) const
{
    const auto position = assignments_.find(orderNumber);
    if (position == assignments_.end())
    {
        throw OrderNotFoundException("Назначение для заказа не найдено");
    }
    return position->second;
}

int DeliveryService::activeAssignments() const
{
    return static_cast<int>(assignments_.size());
}

int DeliveryService::completedDeliveries() const
{
    return completedCount_;
}

}
