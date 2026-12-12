#include "payment/LoyaltyProgram.h"

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kKopecksInRuble = 100;
constexpr int kMaxRedeemPercentLimit = 50;

} // namespace

LoyaltyProgram::LoyaltyProgram(int pointsPerRuble, int maxRedeemPercent)
    : pointsPerRuble_(pointsPerRuble),
      maxRedeemPercent_(maxRedeemPercent)
{
    if (pointsPerRuble_ < 0)
    {
        throw InvalidDataException("Баллы за рубль не могут быть отрицательными");
    }
    if (maxRedeemPercent_ < 0 || maxRedeemPercent_ > kMaxRedeemPercentLimit)
    {
        throw InvalidDataException("Максимум списания должен быть от 0 до 50");
    }
}

int LoyaltyProgram::pointsPerRuble() const
{
    return pointsPerRuble_;
}

int LoyaltyProgram::maxRedeemPercent() const
{
    return maxRedeemPercent_;
}

int LoyaltyProgram::pointsFor(const Money& orderTotal) const
{
    const long long rubles = orderTotal.kopecks() / kKopecksInRuble;
    return static_cast<int>(rubles) * pointsPerRuble_;
}

Money LoyaltyProgram::maxRedeemFor(const Money& orderTotal) const
{
    return orderTotal.percentOf(maxRedeemPercent_);
}

}
