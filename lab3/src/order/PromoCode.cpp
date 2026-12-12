#include "order/PromoCode.h"

#include <utility>

#include "error/InvalidDataException.h"
#include "error/InvalidPromoException.h"

namespace delivery
{

namespace
{

constexpr int kMinDiscountPercent = 1;
constexpr int kMaxDiscountPercent = 50;

} // namespace

PromoCode::PromoCode(std::string code, int discountPercent, long long minOrderKopecks,
                     int usageLimit)
    : code_(std::move(code)),
      discountPercent_(discountPercent),
      minOrderKopecks_(minOrderKopecks),
      usageLimit_(usageLimit),
      usedCount_(0)
{
    if (code_.empty())
    {
        throw InvalidDataException("Код промокода не может быть пустым");
    }
    if (discountPercent_ < kMinDiscountPercent || discountPercent_ > kMaxDiscountPercent)
    {
        throw InvalidDataException("Скидка промокода должна быть от 1 до 50 процентов");
    }
    if (usageLimit_ <= 0)
    {
        throw InvalidDataException("Лимит активаций должен быть положительным");
    }
    if (minOrderKopecks_ < 0)
    {
        throw InvalidDataException("Минимальная сумма не может быть отрицательной");
    }
}

const std::string& PromoCode::code() const
{
    return code_;
}

int PromoCode::discountPercent() const
{
    return discountPercent_;
}

Money PromoCode::minOrder() const
{
    return Money::fromKopecks(minOrderKopecks_);
}

int PromoCode::usageLimit() const
{
    return usageLimit_;
}

int PromoCode::usedCount() const
{
    return usedCount_;
}

void PromoCode::requireApplicableTo(const Money& orderTotal) const
{
    if (usedCount_ >= usageLimit_)
    {
        throw InvalidPromoException("Лимит активаций промокода исчерпан");
    }
    if (orderTotal < minOrder())
    {
        throw InvalidPromoException("Сумма заказа ниже минимальной для промокода");
    }
}

Money PromoCode::discountFor(const Money& orderTotal) const
{
    return orderTotal.percentOf(discountPercent_);
}

void PromoCode::markUsed()
{
    if (usedCount_ >= usageLimit_)
    {
        throw InvalidPromoException("Лимит активаций промокода исчерпан");
    }
    usedCount_ += 1;
}

bool PromoCode::operator==(const PromoCode& other) const
{
    return code_ == other.code_;
}

bool PromoCode::operator!=(const PromoCode& other) const
{
    return !(*this == other);
}

}
