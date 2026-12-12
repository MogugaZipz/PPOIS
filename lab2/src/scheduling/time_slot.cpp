#include "exceptions.h"
#include "scheduling/scheduling.h"

TimeSlot::TimeSlot(const Date& date, const TimeInterval& interval): date(date), interval(interval), booked(false)
{
}

void TimeSlot::book()
{
    if (booked)
    {
        throw SlotAlreadyBookedException("Это время уже занято");
    }
    booked = true;
}

void TimeSlot::release()
{
    booked = false;
}

const Date& TimeSlot::get_date() const
{
    return date;
}

const TimeInterval& TimeSlot::get_interval() const
{
    return interval;
}

bool TimeSlot::is_booked() const
{
    return booked;
}
