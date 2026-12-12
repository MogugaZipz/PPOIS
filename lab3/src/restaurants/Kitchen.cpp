#include "restaurants/Kitchen.h"

#include "error/InvalidDataException.h"
#include <algorithm>
#include <numeric>

namespace delivery
{

Kitchen::Kitchen()
    : stations_(),
      queue_()
{
}

void Kitchen::addStation(const KitchenStation& station)
{
    if (findStation(station.type()) != nullptr)
    {
        throw InvalidDataException("Станция такого типа уже есть на кухне");
    }
    stations_.push_back(station);
}

void Kitchen::acceptOrder(const std::string& orderNumber, int positions, StationType stationType)
{
    KitchenStation* station = findStation(stationType);
    if (station == nullptr)
    {
        throw InvalidDataException("На кухне нет станции такого типа");
    }
    if (positions <= 0)
    {
        throw InvalidDataException("Число позиций должно быть положительным");
    }
    if (station->freeCount() < positions)
    {
        throw InvalidDataException("На станции не хватает мест для заказа");
    }
    for (int index = 0; index < positions; ++index)
    {
        station->occupy();
    }
    queue_.push_back(QueueEntry{orderNumber, stationType, positions});
}

void Kitchen::completeOrder(const std::string& orderNumber, StationType stationType)
{
    for (std::size_t index = 0; index < queue_.size(); ++index)
    {
        if (queue_[index].orderNumber == orderNumber && queue_[index].stationType == stationType)
        {
            KitchenStation* station = findStation(stationType);
            for (int step = 0; step < queue_[index].positions; ++step)
            {
                station->release();
            }
            queue_.erase(queue_.begin() + static_cast<std::ptrdiff_t>(index));
            return;
        }
    }
    throw InvalidDataException("Заказа нет в очереди приготовления");
}

int Kitchen::queueLength() const
{
    return static_cast<int>(queue_.size());
}

const std::vector<KitchenStation>& Kitchen::stations() const
{
    return stations_;
}

const KitchenStation* Kitchen::findStation(StationType stationType) const
{
    const auto position = std::find_if(stations_.begin(), stations_.end(),
        [stationType](const KitchenStation& station) { return station.type() == stationType; });
    if (position == stations_.end())
    {
        return nullptr;
    }
    return &*position;
}

int Kitchen::totalBusy() const
{
    const int total = std::accumulate(stations_.begin(), stations_.end(), 0,
        [](int sum, const KitchenStation& station) { return sum + station.busyCount(); });
    return total;
}

KitchenStation* Kitchen::findStation(StationType stationType)
{
    const auto position = std::find_if(stations_.begin(), stations_.end(),
        [stationType](const KitchenStation& station) { return station.type() == stationType; });
    if (position == stations_.end())
    {
        return nullptr;
    }
    return &*position;
}

}
