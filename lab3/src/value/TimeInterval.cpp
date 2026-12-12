#include "value/TimeInterval.h"

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMinutesInDay = 24 * 60;
constexpr int kClosedMarker = -1;

} // namespace

TimeInterval::TimeInterval(int startMinutes, int endMinutes)
    : startMinutes_(startMinutes),
      endMinutes_(endMinutes)
{
    if (startMinutes < 0 || startMinutes >= kMinutesInDay)
    {
        throw InvalidDataException("Минута начала вне суток");
    }
    if (endMinutes <= 0 || endMinutes > kMinutesInDay)
    {
        throw InvalidDataException("Минута конца вне суток");
    }
    if (startMinutes >= endMinutes)
    {
        throw InvalidDataException("Начало интервала должно быть меньше конца");
    }
}

TimeInterval::TimeInterval()
    : startMinutes_(kClosedMarker),
      endMinutes_(kClosedMarker)
{
}

int TimeInterval::startMinutes() const
{
    return startMinutes_;
}

int TimeInterval::endMinutes() const
{
    return endMinutes_;
}

bool TimeInterval::isClosed() const
{
    return startMinutes_ == kClosedMarker;
}

int TimeInterval::duration() const
{
    if (isClosed())
    {
        return 0;
    }
    return endMinutes_ - startMinutes_;
}

bool TimeInterval::contains(int minutes) const
{
    if (isClosed())
    {
        return false;
    }
    return minutes >= startMinutes_ && minutes < endMinutes_;
}

bool TimeInterval::overlaps(const TimeInterval& other) const
{
    if (isClosed() || other.isClosed())
    {
        return false;
    }
    return startMinutes_ < other.endMinutes_ && other.startMinutes_ < endMinutes_;
}

bool TimeInterval::operator==(const TimeInterval& other) const
{
    return startMinutes_ == other.startMinutes_ && endMinutes_ == other.endMinutes_;
}

bool TimeInterval::operator!=(const TimeInterval& other) const
{
    return !(*this == other);
}

}
