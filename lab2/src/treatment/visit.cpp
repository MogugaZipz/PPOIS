#include "exceptions.h"
#include "patients/patients.h"
#include "scheduling/scheduling.h"
#include "treatment/treatment.h"

Visit::Visit(Appointment* appointment, const std::string& complaints, const VitalSigns& vitals):
    appointment(appointment), complaints(complaints), vitals(vitals)
{
}

void Visit::add_diagnosis(const Diagnosis& diagnosis)
{
    diagnoses.push_back(diagnosis);
}

MedicalRecord Visit::finish(MedicalCard& card, const Date& date, int doctor_id)
{
    if (diagnoses.empty())
    {
        throw InvalidDataException("Без диагноза приём не завершить");
    }
    MedicalRecord record(date, doctor_id, diagnoses.front(), complaints);
    card.add_record(record);
    appointment->complete();
    return record;
}
