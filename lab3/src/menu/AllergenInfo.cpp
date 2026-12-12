#include "menu/AllergenInfo.h"
#include <algorithm>

namespace delivery
{

AllergenInfo::AllergenInfo()
    : allergens_()
{
}

AllergenInfo::AllergenInfo(std::vector<Allergen> allergens)
    : allergens_()
{
    for (Allergen allergen : allergens)
    {
        add(allergen);
    }
}

void AllergenInfo::add(Allergen allergen)
{
    if (!contains(allergen))
    {
        allergens_.push_back(allergen);
    }
}

bool AllergenInfo::contains(Allergen allergen) const
{
    return std::any_of(allergens_.begin(), allergens_.end(),
                       [allergen](Allergen current) { return current == allergen; });
}

bool AllergenInfo::isEmpty() const
{
    return allergens_.empty();
}

std::size_t AllergenInfo::size() const
{
    return allergens_.size();
}

const std::vector<Allergen>& AllergenInfo::allergens() const
{
    return allergens_;
}

bool AllergenInfo::conflictsWith(const AllergenInfo& other) const
{
    for (Allergen allergen : allergens_)
    {
        if (other.contains(allergen))
        {
            return true;
        }
    }
    return false;
}

bool AllergenInfo::operator==(const AllergenInfo& other) const
{
    if (allergens_.size() != other.allergens_.size())
    {
        return false;
    }
    for (Allergen allergen : allergens_)
    {
        if (!other.contains(allergen))
        {
            return false;
        }
    }
    return true;
}

bool AllergenInfo::operator!=(const AllergenInfo& other) const
{
    return !(*this == other);
}

}
