#include "value/Money.h"

#include <ostream>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr long long kZeroKopecks = 0;
constexpr int kFullPercent = 100;
constexpr long long kKopecksInRuble = 100;

long long requireNonNegative(long long kopecks)
{
    if (kopecks < kZeroKopecks)
    {
        throw InvalidDataException("Денежная сумма не может быть отрицательной");
    }
    return kopecks;
}

} // namespace

Money Money::fromRubles(long long rubles)
{
    return fromKopecks(requireNonNegative(rubles) * kKopecksInRuble);
}

Money Money::fromKopecks(long long kopecks)
{
    return Money(requireNonNegative(kopecks));
}

Money::Money()
    : kopecks_(kZeroKopecks)
{
}

Money::Money(long long kopecks)
    : kopecks_(kopecks)
{
}

long long Money::kopecks() const
{
    return kopecks_;
}

bool Money::isZero() const
{
    return kopecks_ == kZeroKopecks;
}

Money Money::plus(const Money& other) const
{
    return Money(kopecks_ + other.kopecks_);
}

Money Money::minus(const Money& other) const
{
    if (other.kopecks_ > kopecks_)
    {
        throw InvalidDataException("Вычитание даёт отрицательную сумму");
    }
    return Money(kopecks_ - other.kopecks_);
}

Money Money::minusOrZero(const Money& other) const
{
    if (other.kopecks_ > kopecks_)
    {
        return Money();
    }
    return Money(kopecks_ - other.kopecks_);
}

Money Money::percentOf(int percent) const
{
    if (percent < 0 || percent > kFullPercent)
    {
        throw InvalidDataException("Процент должен быть от 0 до 100");
    }
    const long long scaled = kopecks_ * percent;
    const long long whole = scaled / kFullPercent;
    const long long remainder = scaled % kFullPercent;
    const long long rounding = remainder > kZeroKopecks ? 1 : 0;
    return Money(whole + rounding);
}

bool Money::operator<(const Money& other) const
{
    return kopecks_ < other.kopecks_;
}

bool Money::operator==(const Money& other) const
{
    return kopecks_ == other.kopecks_;
}

bool Money::operator!=(const Money& other) const
{
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Money& money)
{
    const long long rubles = money.kopecks_ / kKopecksInRuble;
    const long long remainder = money.kopecks_ % kKopecksInRuble;
    os << rubles << '.' << (remainder < 10 ? "0" : "") << remainder << " руб.";
    return os;
}

}
