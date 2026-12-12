#include "service/NotificationService.h"

#include <iterator>
#include <algorithm>
#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

std::string describe(OrderStatus status)
{
    switch (status)
    {
    case OrderStatus::New:
        return "принят";
    case OrderStatus::Confirmed:
        return "подтверждён";
    case OrderStatus::Cooking:
        return "готовится";
    case OrderStatus::Ready:
        return "приготовлен";
    case OrderStatus::Assigned:
        return "передан курьеру";
    case OrderStatus::PickedUp:
        return "в пути";
    case OrderStatus::Delivered:
        return "доставлен";
    case OrderStatus::Cancelled:
        return "отменён";
    }
    return "неизвестен";
}

} // namespace

NotificationService::NotificationService()
    : sent_()
{
}

void NotificationService::notifyStatus(const Order& order, int atMinute)
{
    notify(order.customer().contact().phone(), messageForStatus(order), atMinute);
}

void NotificationService::notify(const std::string& phone, const std::string& message,
                                 int atMinute)
{
    sent_.push_back(Notification(phone, message, atMinute));
}

const std::vector<Notification>& NotificationService::sent() const
{
    return sent_;
}

std::vector<Notification> NotificationService::forRecipient(const std::string& phone) const
{
    std::vector<Notification> result;
    std::copy_if(sent_.begin(), sent_.end(), std::back_inserter(result),
                 [&phone](const Notification& notification) {
                     return notification.recipientPhone() == phone;
                 });
    return result;
}

std::size_t NotificationService::sentCount() const
{
    return sent_.size();
}

std::string NotificationService::messageForStatus(const Order& order)
{
    return "Заказ «" + order.number() + "» " + describe(order.status());
}

}
