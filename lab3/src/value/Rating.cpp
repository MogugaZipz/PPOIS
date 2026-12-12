#include "value/Rating.h"

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMinStars = 1;
constexpr int kMaxStars = 5;
constexpr double kHalfStarRounding = 0.5;

} // namespace

Rating::Rating()
    : sum_(0),
      count_(0)
{
}

void Rating::addVote(int stars)
{
    if (stars < kMinStars || stars > kMaxStars)
    {
        throw InvalidDataException("Оценка должна быть от 1 до 5 звёзд");
    }
    sum_ += stars;
    count_ += 1;
}

int Rating::count() const
{
    return count_;
}

double Rating::average() const
{
    if (count_ == 0)
    {
        return 0.0;
    }
    const double raw = static_cast<double>(sum_) / static_cast<double>(count_);
    const double rounded = static_cast<int>(raw / kHalfStarRounding) * kHalfStarRounding;
    return rounded;
}

bool Rating::operator==(const Rating& other) const
{
    return sum_ == other.sum_ && count_ == other.count_;
}

bool Rating::operator!=(const Rating& other) const
{
    return !(*this == other);
}

}
