#include "delivery/DeliveryTracking.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

DeliveryTracking::DeliveryTracking(std::string orderNumber)
    : orderNumber_(std::move(orderNumber)),
      events_()
{
    if (orderNumber_.empty())
    {
        throw InvalidDataException("Номер заказа отслеживания не может быть пустым");
    }
}

const std::string& DeliveryTracking::orderNumber() const
{
    return orderNumber_;
}

void DeliveryTracking::addEvent(const std::string& description, int atMinute)
{
    if (description.empty())
    {
        throw InvalidDataException("Описание события не может быть пустым");
    }
    events_.push_back(Event{description, atMinute});
}

const std::vector<DeliveryTracking::Event>& DeliveryTracking::events() const
{
    return events_;
}

std::size_t DeliveryTracking::eventCount() const
{
    return events_.size();
}

const DeliveryTracking::Event& DeliveryTracking::lastEvent() const
{
    if (events_.empty())
    {
        throw InvalidDataException("Журнал отслеживания пуст");
    }
    return events_.back();
}

}
