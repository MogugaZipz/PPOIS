#include "clinic/clinic.h"

ReportGenerator::ReportGenerator(const Polyclinic& clinic): clinic(clinic)
{
}

std::map<int, double> ReportGenerator::doctor_workload(const Date& date) const
{
    std::map<int, double> workload;
    for (const Department& department : clinic.get_departments())
    {
        for (Doctor* doctor : department.get_doctors())
        {
            workload[doctor->get_employee_id()] = doctor->get_schedule().load_on(date);
        }
    }
    return workload;
}

std::map<std::string, int> ReportGenerator::diagnosis_frequency() const
{
    std::map<std::string, int> frequency;
    for (const Patient& patient : clinic.get_patients())
    {
        for (const MedicalRecord& record : patient.get_card().get_records())
        {
            const Icd10Code& code = record.get_diagnosis().get_code();
            ++frequency[code.get_code()];
        }
    }
    return frequency;
}

double ReportGenerator::revenue() const
{
    double total = 0.0;
    for (const Payment& payment : clinic.get_payments())
    {
        total += payment.get_due();
    }
    return total;
}
