#include "exceptions.h"
#include "lab/lab.h"
#include "patients/patients.h"
#include "pharmacy/pharmacy.h"
#include "staff/staff.h"

Nurse::Nurse(const Employee& employee, Cabinet* cabinet, bool vaccination_certified):
    Employee(employee), cabinet(cabinet), vaccination_certified(vaccination_certified)
{
}

VaccinationRecord Nurse::vaccinate(Patient& patient, const Vaccine& vaccine, Inventory& inventory,
                                   const Date& date) const
{
    if (!vaccination_certified)
    {
        throw NotQualifiedException("Нет допуска к вакцинации");
    }
    const VaccinationRecord* last_dose = patient.get_card().last_vaccination(vaccine);
    if (last_dose != nullptr && !vaccine.is_interval_satisfied(last_dose->get_date(), date))
    {
        throw VaccinationIntervalException("Не выдержан интервал между дозами");
    }
    inventory.consume(vaccine.get_name(), 1);
    int dose_number = last_dose == nullptr ? 1 : last_dose->get_dose_number() + 1;
    VaccinationRecord record(vaccine, date, dose_number);
    patient.get_card().add_vaccination(record);
    return record;
}

void Nurse::take_sample(LabOrder& order) const
{
    order.mark_sample_taken();
}
