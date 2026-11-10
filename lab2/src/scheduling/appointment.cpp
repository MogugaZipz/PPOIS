#include "exceptions.h"
#include "scheduling/scheduling.h"

Appointment::Appointment(int appointment_id, Patient* patient, Doctor* doctor, TimeSlot* slot):
    appointment_id(appointment_id), patient(patient), doctor(doctor), slot(slot), status(AppointmentStatus::BOOKED)
{
}

void Appointment::cancel()
{
    if (status == AppointmentStatus::COMPLETED || status == AppointmentStatus::CANCELLED)
    {
        throw InvalidDataException("Запись уже закрыта");
    }
    slot->release();
    status = AppointmentStatus::CANCELLED;
}

void Appointment::mark_arrived()
{
    if (status != AppointmentStatus::BOOKED)
    {
        throw InvalidDataException("Отметить можно только ожидающую запись");
    }
    status = AppointmentStatus::ARRIVED;
}

void Appointment::complete()
{
    if (status != AppointmentStatus::ARRIVED)
    {
        throw InvalidDataException("Завершить можно только приём отмеченного пациента");
    }
    status = AppointmentStatus::COMPLETED;
}

AppointmentStatus Appointment::get_status() const
{
    return status;
}
