#include "core/core.h"
#include "exceptions.h"

TimeInterval::TimeInterval(int start_minute, int end_minute): start_minute(start_minute), end_minute(end_minute)
{
    if (start_minute < 0 || end_minute > config::MINUTES_IN_DAY || start_minute >= end_minute)
    {
        throw InvalidDataException("Некорректный интервал времени");
    }
}

bool TimeInterval::overlaps(const TimeInterval& other) const
{
    return start_minute < other.end_minute && other.start_minute < end_minute;
}

int TimeInterval::duration_minutes() const
{
    return end_minute - start_minute;
}

int TimeInterval::get_start_minute() const
{
    return start_minute;
}

std::string TimeInterval::to_string() const
{
    return format_time(start_minute) + "-" + format_time(end_minute);
}

std::string TimeInterval::format_time(int minute_of_day)
{
    int minutes = minute_of_day % config::MINUTES_IN_HOUR;
    std::string minutes_text = minutes < config::TWO_DIGIT_NUMBER ? "0" + std::to_string(minutes) : std::to_string(minutes);
    return std::to_string(minute_of_day / config::MINUTES_IN_HOUR) + ":" + minutes_text;
}
