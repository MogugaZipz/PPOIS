#include "registry/CourierRegistry.h"

#include "error/InvalidDataException.h"
#include <algorithm>
#include <iterator>

namespace delivery
{

void CourierRegistry::registerCourier(std::shared_ptr<Courier> courier)
{
    if (courier == nullptr)
    {
        throw InvalidDataException("Курьер не задан");
    }
    if (findByName(courier->name()) != nullptr)
    {
        throw InvalidDataException("Курьер с таким именем уже зарегистрирован");
    }
    couriers_.push_back(std::move(courier));
}

std::shared_ptr<Courier> CourierRegistry::findByName(const std::string& name) const
{
    const auto position = std::find_if(couriers_.begin(), couriers_.end(),
        [&name](const std::shared_ptr<Courier>& courier) { return courier->name() == name; });
    if (position == couriers_.end())
    {
        return nullptr;
    }
    return *position;
}

std::vector<std::shared_ptr<Courier>> CourierRegistry::availableCouriers() const
{
    std::vector<std::shared_ptr<Courier>> result;
    std::copy_if(couriers_.begin(), couriers_.end(), std::back_inserter(result),
                 [](const std::shared_ptr<Courier>& courier) {
                     return courier->status() == CourierStatus::Available;
                 });
    return result;
}

const std::vector<std::shared_ptr<Courier>>& CourierRegistry::couriers() const
{
    return couriers_;
}

std::size_t CourierRegistry::size() const
{
    return couriers_.size();
}

void CourierRegistry::clear()
{
    couriers_.clear();
}

}
