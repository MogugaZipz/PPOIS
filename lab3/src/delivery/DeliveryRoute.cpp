#include "delivery/DeliveryRoute.h"

#include <cmath>
#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr std::size_t kMinStops = 2;

} // namespace

DeliveryRoute::DeliveryRoute(std::string orderNumber, std::vector<DeliveryStop> stops)
    : orderNumber_(std::move(orderNumber)),
      stops_(std::move(stops))
{
    if (orderNumber_.empty())
    {
        throw InvalidDataException("Номер заказа маршрута не может быть пустым");
    }
    if (stops_.size() < kMinStops)
    {
        throw InvalidDataException("Маршруту нужны минимум две точки");
    }
}

const std::string& DeliveryRoute::orderNumber() const
{
    return orderNumber_;
}

const std::vector<DeliveryStop>& DeliveryRoute::stops() const
{
    return stops_;
}

std::size_t DeliveryRoute::stopCount() const
{
    return stops_.size();
}

double DeliveryRoute::lengthKm() const
{
    double total = 0.0;
    for (std::size_t index = 1; index < stops_.size(); ++index)
    {
        total += stops_[index - 1].point().distanceTo(stops_[index].point());
    }
    return total;
}

int DeliveryRoute::estimatedMinutes(double speedKmh) const
{
    if (speedKmh <= 0.0)
    {
        throw InvalidDataException("Скорость должна быть положительной");
    }
    const double minutes = lengthKm() / speedKmh * 60.0;
    return static_cast<int>(std::ceil(minutes));
}

bool DeliveryRoute::operator==(const DeliveryRoute& other) const
{
    return orderNumber_ == other.orderNumber_ && stops_ == other.stops_;
}

bool DeliveryRoute::operator!=(const DeliveryRoute& other) const
{
    return !(*this == other);
}

}
