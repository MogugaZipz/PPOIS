#include <string>
#include "exceptions.h"
#include "patients/patients.h"
#include "scheduling/scheduling.h"
#include "staff/staff.h"
#include "treatment/treatment.h"

BookingService::BookingService(): next_id(1)
{
}

Appointment& BookingService::book(Patient& patient, Doctor& doctor, const Date& from, Referral* referral)
{
    bool referral_needed = doctor.get_specialization().needs_referral();
    if (referral_needed && !is_suitable_referral(referral, patient, doctor, from))
    {
        throw ReferralRequiredException("К этому специалисту нужно действующее направление");
    }
    if (static_cast<int>(active_for(patient).size()) >= config::MAX_ACTIVE_APPOINTMENTS)
    {
        throw AppointmentLimitExceededException("Слишком много активных записей");
    }
    if (!doctor.can_treat(patient, from))
    {
        throw NotQualifiedException("Врач не принимает этого пациента");
    }
    TimeSlot* slot = find_slot(doctor, from);
    if (referral_needed)
    {
        referral->use(from);
    }
    return create(patient, doctor, slot);
}

void BookingService::cancel(int appointment_id)
{
    find_by_id(appointment_id).cancel();
}

Appointment& BookingService::reschedule(int appointment_id, const Date& new_from)
{
    Appointment& old_appointment = find_by_id(appointment_id);
    TimeSlot* new_slot = find_slot(*old_appointment.get_doctor(), new_from);
    old_appointment.cancel();
    return create(*old_appointment.get_patient(), *old_appointment.get_doctor(), new_slot);
}

Appointment& BookingService::find_by_id(int appointment_id)
{
    for (Appointment& appointment : appointments)
    {
        if (appointment.get_appointment_id() == appointment_id)
        {
            return appointment;
        }
    }
    throw NotFoundException("Запись не найдена: " + std::to_string(appointment_id));
}

std::vector<Appointment*> BookingService::active_for(const Patient& patient)
{
    std::vector<Appointment*> result;
    for (Appointment& appointment : appointments)
    {
        AppointmentStatus status = appointment.get_status();
        bool active = status == AppointmentStatus::BOOKED || status == AppointmentStatus::ARRIVED;
        if (active && appointment.get_patient() == &patient)
        {
            result.push_back(&appointment);
        }
    }
    return result;
}

bool BookingService::is_suitable_referral(const Referral* referral, const Patient& patient, const Doctor& doctor,
                                          const Date& date)
{
    if (referral == nullptr)
    {
        return false;
    }
    bool same_patient = referral->get_patient_id() == patient.get_patient_id();
    bool to_specialist = referral->get_type() == ReferralType::SPECIALIST;
    bool same_specialization = referral->get_target_code() == doctor.get_specialization().get_code();
    return same_patient && to_specialist && same_specialization && referral->is_valid_on(date);
}

TimeSlot* BookingService::find_slot(Doctor& doctor, const Date& from)
{
    TimeSlot* slot = doctor.get_schedule().find_free_slot(from);
    if (slot == nullptr)
    {
        throw NoFreeSlotException("У врача нет свободного времени");
    }
    return slot;
}

Appointment& BookingService::create(Patient& patient, Doctor& doctor, TimeSlot* slot)
{
    slot->book();
    appointments.emplace_back(next_id++, &patient, &doctor, slot);
    return appointments.back();
}
