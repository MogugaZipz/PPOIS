#include "pharmacy/pharmacy.h"

VaccinationRecord::VaccinationRecord(const Vaccine& vaccine, const Date& date, int dose_number):
    vaccine(vaccine), date(date), dose_number(dose_number)
{
}

bool VaccinationRecord::completes_course() const
{
    return dose_number == vaccine.get_doses_required();
}

const Vaccine& VaccinationRecord::get_vaccine() const
{
    return vaccine;
}

const Date& VaccinationRecord::get_date() const
{
    return date;
}

int VaccinationRecord::get_dose_number() const
{
    return dose_number;
}
