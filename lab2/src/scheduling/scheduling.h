#ifndef SCHEDULING_H
#define SCHEDULING_H

#include <deque>
#include <string>
#include <vector>
#include "core/core.h"
#include "enums.h"

class Patient;
class Doctor;
class Specialization;

class Cabinet
{
public:
    Cabinet(const std::string& number, int floor, CabinetType type);

    bool is_for_consultation() const;

private:
    std::string number;
    int floor;
    CabinetType type;
};

class WorkShift
{
public:
    WorkShift(const Date& date, const TimeInterval& interval, Cabinet* cabinet);

    bool conflicts_with(const WorkShift& other) const;

    const Date& get_date() const;
    const TimeInterval& get_interval() const;

private:
    Date date;
    TimeInterval interval;
    Cabinet* cabinet;
};

class TimeSlot
{
public:
    TimeSlot(const Date& date, const TimeInterval& interval);

    void book();
    void release();

    const Date& get_date() const;
    const TimeInterval& get_interval() const;
    bool is_booked() const;

private:
    Date date;
    TimeInterval interval;
    bool booked;
};

class Schedule
{
public:
    void add_shift(const WorkShift& shift, const Specialization& specialization);
    TimeSlot* find_free_slot(const Date& from);
    std::vector<TimeSlot*> free_slots_on(const Date& date);
    double load_on(const Date& date) const;

private:
    std::vector<WorkShift> shifts;
    std::vector<TimeSlot> slots;

    static bool is_earlier(const TimeSlot& first, const TimeSlot& second);
};

class Appointment
{
public:
    Appointment(int appointment_id, Patient* patient, Doctor* doctor, TimeSlot* slot);

    void cancel();
    void mark_arrived();
    void complete();

    AppointmentStatus get_status() const;

private:
    int appointment_id;
    Patient* patient;
    Doctor* doctor;
    TimeSlot* slot;
    AppointmentStatus status;
};

class Ticket
{
public:
    Ticket(const std::string& number, const Appointment* appointment);

    const std::string& get_number() const;

private:
    std::string number;
    const Appointment* appointment;
};

class ElectronicQueue
{
public:
    explicit ElectronicQueue(Cabinet* cabinet);

    void check_in(const Ticket& ticket);
    Ticket call_next();
    int position_of(const std::string& ticket_number) const;

private:
    Cabinet* cabinet;
    std::deque<Ticket> tickets;
    int called_count;
};

#endif
