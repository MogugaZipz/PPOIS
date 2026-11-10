#include "scheduling/scheduling.h"

WorkShift::WorkShift(const Date& date, const TimeInterval& interval, Cabinet* cabinet):
    date(date), interval(interval), cabinet(cabinet)
{
}

bool WorkShift::conflicts_with(const WorkShift& other) const
{
    return date == other.date && interval.overlaps(other.interval);
}

const Date& WorkShift::get_date() const
{
    return date;
}

const TimeInterval& WorkShift::get_interval() const
{
    return interval;
}
