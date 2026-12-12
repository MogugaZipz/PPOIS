#include "registry/PromoRegistry.h"

#include "error/InvalidDataException.h"
#include <algorithm>

namespace delivery
{

void PromoRegistry::addPromo(const PromoCode& promo)
{
    if (findByCode(promo.code()) != nullptr)
    {
        throw InvalidDataException("Промокод с таким кодом уже есть");
    }
    promos_.push_back(promo);
}

PromoCode* PromoRegistry::findByCode(const std::string& code)
{
    const auto position = std::find_if(promos_.begin(), promos_.end(),
        [&code](const PromoCode& promo) { return promo.code() == code; });
    if (position == promos_.end())
    {
        return nullptr;
    }
    return &*position;
}

const PromoCode* PromoRegistry::findByCode(const std::string& code) const
{
    const auto position = std::find_if(promos_.begin(), promos_.end(),
        [&code](const PromoCode& promo) { return promo.code() == code; });
    if (position == promos_.end())
    {
        return nullptr;
    }
    return &*position;
}

const std::vector<PromoCode>& PromoRegistry::promos() const
{
    return promos_;
}

std::size_t PromoRegistry::size() const
{
    return promos_.size();
}

void PromoRegistry::clear()
{
    promos_.clear();
}

}
