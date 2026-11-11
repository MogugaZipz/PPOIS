#include "exceptions.h"
#include "staff/staff.h"

Specialization::Specialization(const std::string& code, const std::string& name, int slot_minutes,
                               bool requires_referral):
    code(code), name(name), slot_minutes(slot_minutes), requires_referral(requires_referral)
{
    if (slot_minutes <= 0)
    {
        throw InvalidDataException("Длительность приёма должна быть больше нуля");
    }
}

int Specialization::slots_in(const TimeInterval& interval) const
{
    return interval.duration_minutes() / slot_minutes;
}

const std::string& Specialization::get_code() const
{
    return code;
}

int Specialization::get_slot_minutes() const
{
    return slot_minutes;
}

bool Specialization::needs_referral() const
{
    return requires_referral;
}
