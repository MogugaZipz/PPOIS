#include "payment/DiscountPolicy.h"

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMaxDiscountLimit = 50;
constexpr int kNoDiscount = 0;

} // namespace

DiscountPolicy::DiscountPolicy(int maxTotalPercent)
    : maxTotalPercent_(maxTotalPercent)
{
    if (maxTotalPercent_ < 0 || maxTotalPercent_ > kMaxDiscountLimit)
    {
        throw InvalidDataException("Максимум скидки должен быть от 0 до 50");
    }
}

int DiscountPolicy::maxTotalPercent() const
{
    return maxTotalPercent_;
}

int DiscountPolicy::combine(int customerPercent, int promoPercent) const
{
    int total = customerPercent + promoPercent;
    if (total > maxTotalPercent_)
    {
        total = maxTotalPercent_;
    }
    return total;
}

bool DiscountPolicy::isApplicable(int percent) const
{
    return percent > kNoDiscount;
}

}
