#include <string>
#include "exceptions.h"
#include "patients/patients.h"
#include "staff/staff.h"
#include "treatment/treatment.h"

int Doctor::next_document_id = 1;

Doctor::Doctor(const Employee& employee, const Specialization& specialization):
    Employee(employee), specialization(specialization)
{
}

bool Doctor::can_treat(const Patient&, const Date&) const
{
    return true;
}

Visit Doctor::start_visit(Appointment& appointment, const std::string& complaints, const VitalSigns& vitals) const
{
    if (appointment.get_status() != AppointmentStatus::ARRIVED)
    {
        throw InvalidDataException("Пациент не отмечен на приёме");
    }
    return Visit(&appointment, complaints, vitals);
}

Prescription Doctor::prescribe(const Patient& patient, const Medication& medication, const Date& date) const
{
    if (patient.is_allergic_to(medication))
    {
        throw AllergyConflictException("У пациента аллергия на этот препарат");
    }
    return Prescription(next_document_id++, patient.get_patient_id(), medication, date);
}

Referral Doctor::refer(Patient& patient, ReferralType type, const std::string& target_code, const Date& date) const
{
    Referral referral(next_document_id++, patient.get_patient_id(), type, target_code, date);
    patient.get_card().add_referral(referral);
    return referral;
}

SickLeave Doctor::open_sick_leave(Patient& patient, const Diagnosis& diagnosis, const Date& start, int days) const
{
    if (days > config::SICK_LEAVE_DOCTOR_LIMIT_DAYS)
    {
        throw SickLeaveLimitExceededException("Больше лимита врача — только через комиссию");
    }
    std::string number = config::SICK_LEAVE_PREFIX + std::to_string(next_document_id++);
    SickLeave sick_leave(number, patient.get_patient_id(), diagnosis, start, days);
    patient.get_card().add_sick_leave(sick_leave);
    return sick_leave;
}

const Specialization& Doctor::get_specialization() const
{
    return specialization;
}

Schedule& Doctor::get_schedule()
{
    return schedule;
}
