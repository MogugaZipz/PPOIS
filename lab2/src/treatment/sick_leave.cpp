#include "exceptions.h"
#include "treatment/treatment.h"

SickLeave::SickLeave(const std::string& number, int patient_id, const Diagnosis& diagnosis, const Date& start_date,
                     int days):
    number(number), patient_id(patient_id), diagnosis(diagnosis), start_date(start_date), days(days), closed(false)
{
    if (days <= 0)
    {
        throw InvalidDataException("Больничный должен быть хотя бы на один день");
    }
}

void SickLeave::extend(int extra_days, bool commission_approved)
{
    if (closed || extra_days <= 0)
    {
        throw InvalidDataException("Нельзя продлить больничный");
    }
    if (days + extra_days > config::SICK_LEAVE_DOCTOR_LIMIT_DAYS && !commission_approved)
    {
        throw SickLeaveLimitExceededException("Продление сверх лимита только по решению комиссии");
    }
    days += extra_days;
}

void SickLeave::close()
{
    closed = true;
}

bool SickLeave::is_active_on(const Date& date) const
{
    int day_offset = start_date.days_until(date);
    return !closed && day_offset >= 0 && day_offset < days;
}

const std::string& SickLeave::get_number() const
{
    return number;
}
