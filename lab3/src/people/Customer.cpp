#include "people/Customer.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kOrdersPerStep = 5;
constexpr int kPercentPerStep = 2;
constexpr int kMaxDiscountPercent = 10;

} // namespace

Customer::Customer(std::string name, ContactInfo contact, Address address, GeoPoint location,
                   AllergenInfo allergies)
    : name_(std::move(name)),
      contact_(std::move(contact)),
      address_(std::move(address)),
      location_(location),
      allergies_(allergies),
      completedOrders_(0),
      loyaltyPoints_(0)
{
    if (name_.empty())
    {
        throw InvalidDataException("Имя клиента не может быть пустым");
    }
}

const std::string& Customer::name() const
{
    return name_;
}

const ContactInfo& Customer::contact() const
{
    return contact_;
}

const Address& Customer::address() const
{
    return address_;
}

const GeoPoint& Customer::location() const
{
    return location_;
}

const AllergenInfo& Customer::allergies() const
{
    return allergies_;
}

bool Customer::hasAllergyConflict(const AllergenInfo& dishAllergens) const
{
    return allergies_.conflictsWith(dishAllergens);
}

void Customer::recordCompletedOrder()
{
    completedOrders_ += 1;
}

int Customer::completedOrders() const
{
    return completedOrders_;
}

int Customer::loyaltyDiscountPercent() const
{
    return loyaltySteps() * kPercentPerStep;
}

void Customer::addLoyaltyPoints(int earned)
{
    loyaltyPoints_ += earned;
}

int Customer::loyaltyPoints() const
{
    return loyaltyPoints_;
}

bool Customer::operator==(const Customer& other) const
{
    return name_ == other.name_ && contact_ == other.contact_;
}

bool Customer::operator!=(const Customer& other) const
{
    return !(*this == other);
}

int Customer::loyaltySteps() const
{
    const int steps = completedOrders_ / kOrdersPerStep;
    if (steps * kPercentPerStep > kMaxDiscountPercent)
    {
        return kMaxDiscountPercent / kPercentPerStep;
    }
    return steps;
}

}
