#include "patients/patients.h"
#include "staff/staff.h"

Therapist::Therapist(const Employee& employee, const Specialization& specialization, District* district):
    Doctor(employee, specialization), district(district)
{
}

bool Therapist::can_treat(const Patient& patient, const Date& date) const
{
    return patient.is_adult_on(date);
}

bool Therapist::is_responsible_for(const Patient& patient) const
{
    return district != nullptr && district->serves(patient.get_address());
}
