#include "people/CorporateCustomer.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMaxContractDiscountPercent = 30;

} // namespace

CorporateCustomer::CorporateCustomer(std::string name, ContactInfo contact, Address address,
                                     GeoPoint location, AllergenInfo allergies,
                                     std::string companyName, int contractDiscountPercent,
                                     long long monthlyLimitKopecks)
    : Customer(std::move(name), std::move(contact), std::move(address), location, allergies),
      companyName_(std::move(companyName)),
      contractDiscountPercent_(contractDiscountPercent),
      monthlyLimitKopecks_(monthlyLimitKopecks),
      spentThisMonthKopecks_(0)
{
    if (companyName_.empty())
    {
        throw InvalidDataException("Название компании не может быть пустым");
    }
    if (contractDiscountPercent_ < 0 || contractDiscountPercent_ > kMaxContractDiscountPercent)
    {
        throw InvalidDataException("Скидка по договору должна быть от 0 до 30");
    }
    if (monthlyLimitKopecks_ <= 0)
    {
        throw InvalidDataException("Месячный лимит должен быть положительным");
    }
}

const std::string& CorporateCustomer::companyName() const
{
    return companyName_;
}

int CorporateCustomer::contractDiscountPercent() const
{
    return contractDiscountPercent_;
}

long long CorporateCustomer::monthlyLimitKopecks() const
{
    return monthlyLimitKopecks_;
}

void CorporateCustomer::chargeExpenses(Money spent)
{
    if (spentThisMonthKopecks_ + spent.kopecks() > monthlyLimitKopecks_)
    {
        throw InvalidDataException("Месячный лимит расходов компании исчерпан");
    }
    spentThisMonthKopecks_ += spent.kopecks();
}

long long CorporateCustomer::spentThisMonthKopecks() const
{
    return spentThisMonthKopecks_;
}

int CorporateCustomer::loyaltyDiscountPercent() const
{
    const int loyalty = Customer::loyaltyDiscountPercent();
    if (contractDiscountPercent_ > loyalty)
    {
        return contractDiscountPercent_;
    }
    return loyalty;
}

}
