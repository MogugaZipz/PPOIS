#include "pharmacy/pharmacy.h"

Vaccine::Vaccine(const std::string& name, int doses_required, int min_interval_days):
    name(name), doses_required(doses_required), min_interval_days(min_interval_days)
{
}

bool Vaccine::is_interval_satisfied(const Date& last_dose, const Date& date) const
{
    return last_dose.days_until(date) >= min_interval_days;
}

const std::string& Vaccine::get_name() const
{
    return name;
}

int Vaccine::get_doses_required() const
{
    return doses_required;
}
