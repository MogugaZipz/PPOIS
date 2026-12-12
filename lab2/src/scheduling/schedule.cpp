#include "exceptions.h"
#include "scheduling/scheduling.h"
#include "staff/staff.h"

void Schedule::add_shift(const WorkShift& shift, const Specialization& specialization)
{
    for (const WorkShift& existing : shifts)
    {
        if (existing.conflicts_with(shift))
        {
            throw InvalidDataException("Смена пересекается с другой сменой");
        }
    }
    shifts.push_back(shift);
    int slot_minutes = specialization.get_slot_minutes();
    int shift_start = shift.get_interval().get_start_minute();
    int slot_count = specialization.slots_in(shift.get_interval());
    for (int slot_index = 0; slot_index < slot_count; ++slot_index)
    {
        int slot_start = shift_start + slot_index * slot_minutes;
        slots.emplace_back(shift.get_date(), TimeInterval(slot_start, slot_start + slot_minutes));
    }
}

TimeSlot* Schedule::find_free_slot(const Date& from)
{
    TimeSlot* earliest = nullptr;
    for (TimeSlot& slot : slots)
    {
        bool suitable = !slot.is_booked() && !(slot.get_date() < from);
        if (suitable && (earliest == nullptr || is_earlier(slot, *earliest)))
        {
            earliest = &slot;
        }
    }
    return earliest;
}

std::vector<TimeSlot*> Schedule::free_slots_on(const Date& date)
{
    std::vector<TimeSlot*> result;
    for (TimeSlot& slot : slots)
    {
        if (!slot.is_booked() && slot.get_date() == date)
        {
            result.push_back(&slot);
        }
    }
    return result;
}

double Schedule::load_on(const Date& date) const
{
    int total = 0;
    int booked = 0;
    for (const TimeSlot& slot : slots)
    {
        if (slot.get_date() == date)
        {
            ++total;
            booked += slot.is_booked() ? 1 : 0;
        }
    }
    return total == 0 ? 0.0 : static_cast<double>(booked) / total;
}

bool Schedule::is_earlier(const TimeSlot& first, const TimeSlot& second)
{
    if (first.get_date() == second.get_date())
    {
        return first.get_interval().get_start_minute() < second.get_interval().get_start_minute();
    }
    return first.get_date() < second.get_date();
}
