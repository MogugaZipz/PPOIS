#include "patients/patients.h"
#include "staff/staff.h"

Pediatrician::Pediatrician(const Employee& employee, const Specialization& specialization, int max_patient_age):
    Doctor(employee, specialization), max_patient_age(max_patient_age)
{
}

bool Pediatrician::can_treat(const Patient& patient, const Date& date) const
{
    return is_child(patient, date);
}

bool Pediatrician::is_child(const Patient& patient, const Date& date) const
{
    return patient.age_on(date) < max_patient_age;
}
