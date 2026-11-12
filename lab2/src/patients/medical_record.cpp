#include "patients/patients.h"

MedicalRecord::MedicalRecord(const Date& date, int doctor_id, const Diagnosis& diagnosis, const std::string& notes):
    date(date), doctor_id(doctor_id), diagnosis(diagnosis), notes(notes)
{
}

const Diagnosis& MedicalRecord::get_diagnosis() const
{
    return diagnosis;
}
