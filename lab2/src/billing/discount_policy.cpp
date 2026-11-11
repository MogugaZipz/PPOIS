#include <algorithm>
#include "billing/billing.h"
#include "patients/patients.h"

DiscountPolicy::DiscountPolicy(const std::map<BenefitCategory, double>& percent_by_category):
    percent_by_category(percent_by_category)
{
}

double DiscountPolicy::discount_for(const Patient& patient) const
{
    auto found = percent_by_category.find(patient.get_benefit_category());
    if (found == percent_by_category.end())
    {
        return 0.0;
    }
    return std::min(found->second, config::MAX_DISCOUNT_PERCENT);
}

double DiscountPolicy::apply(double price, const Patient& patient) const
{
    return price * (1.0 - discount_for(patient) / config::PERCENT_BASE);
}
