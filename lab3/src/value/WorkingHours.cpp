#include "value/WorkingHours.h"

#include "error/InvalidDataException.h"
#include <algorithm>

namespace delivery
{

namespace
{

constexpr int kDaysInWeek = 7;

} // namespace

WorkingHours::WorkingHours()
    : days_()
{
}

void WorkingHours::setDay(int dayOfWeek, const TimeInterval& interval)
{
    requireValidDay(dayOfWeek);
    days_[static_cast<std::size_t>(dayOfWeek)] = interval;
}

const TimeInterval& WorkingHours::day(int dayOfWeek) const
{
    requireValidDay(dayOfWeek);
    return days_[static_cast<std::size_t>(dayOfWeek)];
}

bool WorkingHours::isOpenAt(int dayOfWeek, int minutes) const
{
    requireValidDay(dayOfWeek);
    return days_[static_cast<std::size_t>(dayOfWeek)].contains(minutes);
}

int WorkingHours::workingDayCount() const
{
    const auto count = std::count_if(days_.begin(), days_.end(),
                                     [](const TimeInterval& interval) { return !interval.isClosed(); });
    return static_cast<int>(count);
}

bool WorkingHours::operator==(const WorkingHours& other) const
{
    return days_ == other.days_;
}

bool WorkingHours::operator!=(const WorkingHours& other) const
{
    return !(*this == other);
}

void WorkingHours::requireValidDay(int dayOfWeek)
{
    if (dayOfWeek < 0 || dayOfWeek >= kDaysInWeek)
    {
        throw InvalidDataException("День недели должен быть от 0 до 6");
    }
}

}
