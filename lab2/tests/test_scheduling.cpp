#include "catch.hpp"
#include "exceptions.h"
#include "patients/patients.h"
#include "scheduling/scheduling.h"
#include "staff/staff.h"
#include "treatment/treatment.h"

TEST_CASE("Cabinet")
{
    REQUIRE(Cabinet("101", 1, CabinetType::CONSULTATION).is_for_consultation());
    REQUIRE_FALSE(Cabinet("102", 1, CabinetType::LAB).is_for_consultation());
}

TEST_CASE("WorkShift")
{
    Cabinet cabinet("101", 1, CabinetType::CONSULTATION);
    WorkShift morning(Date(10, 11, 2026), TimeInterval(480, 720), &cabinet);
    REQUIRE(morning.get_date() == Date(10, 11, 2026));
    REQUIRE(morning.get_interval().get_start_minute() == 480);
    REQUIRE(morning.conflicts_with(WorkShift(Date(10, 11, 2026), TimeInterval(600, 900), &cabinet)));
    REQUIRE_FALSE(morning.conflicts_with(WorkShift(Date(10, 11, 2026), TimeInterval(720, 900), &cabinet)));
    REQUIRE_FALSE(morning.conflicts_with(WorkShift(Date(11, 11, 2026), TimeInterval(480, 720), &cabinet)));
}

TEST_CASE("TimeSlot")
{
    TimeSlot slot(Date(10, 11, 2026), TimeInterval(480, 500));
    REQUIRE_FALSE(slot.is_booked());
    slot.book();
    REQUIRE(slot.is_booked());
    REQUIRE_THROWS_AS(slot.book(), SlotAlreadyBookedException);
    slot.release();
    REQUIRE_FALSE(slot.is_booked());
}

TEST_CASE("Schedule")
{
    Cabinet cabinet("101", 1, CabinetType::CONSULTATION);
    Specialization therapy("THER", "Терапевт", 20, false);
    Schedule schedule;
    schedule.add_shift(WorkShift(Date(11, 11, 2026), TimeInterval(480, 540), &cabinet), therapy);
    schedule.add_shift(WorkShift(Date(10, 11, 2026), TimeInterval(480, 520), &cabinet), therapy);
    REQUIRE_THROWS_AS(schedule.add_shift(WorkShift(Date(10, 11, 2026), TimeInterval(500, 600), &cabinet), therapy),
                      InvalidDataException);

    REQUIRE(schedule.free_slots_on(Date(11, 11, 2026)).size() == 3);
    TimeSlot* first = schedule.find_free_slot(Date(1, 11, 2026));
    REQUIRE(first->get_date() == Date(10, 11, 2026));
    REQUIRE(first->get_interval().get_start_minute() == 480);
    first->book();
    REQUIRE(schedule.find_free_slot(Date(1, 11, 2026))->get_interval().get_start_minute() == 500);
    REQUIRE(schedule.load_on(Date(10, 11, 2026)) == Approx(0.5));
    REQUIRE(schedule.load_on(Date(12, 11, 2026)) == Approx(0.0));
    REQUIRE(schedule.find_free_slot(Date(12, 11, 2026)) == nullptr);
}

TEST_CASE("Appointment")
{
    TimeSlot slot(Date(10, 11, 2026), TimeInterval(480, 500));
    slot.book();
    Appointment appointment(1, nullptr, nullptr, &slot);
    REQUIRE(appointment.get_status() == AppointmentStatus::BOOKED);
    REQUIRE_THROWS_AS(appointment.complete(), InvalidDataException);
    appointment.mark_arrived();
    REQUIRE_THROWS_AS(appointment.mark_arrived(), InvalidDataException);
    appointment.complete();
    REQUIRE(appointment.get_status() == AppointmentStatus::COMPLETED);
    REQUIRE_THROWS_AS(appointment.cancel(), InvalidDataException);

    Appointment cancelled(2, nullptr, nullptr, &slot);
    cancelled.cancel();
    REQUIRE(cancelled.get_status() == AppointmentStatus::CANCELLED);
    REQUIRE_FALSE(slot.is_booked());
}

namespace
{
Person make_person(const Date& birth_date)
{
    return Person("Ольга", "Сидорова", birth_date, Address("Сурганова", "4"), ContactInfo("+375291234567"));
}

Employee make_employee()
{
    return Employee(make_person(Date(1, 5, 1980)), 7, Date(1, 9, 2010), 2000.0);
}
}

TEST_CASE("BookingService")
{
    Cabinet cabinet("101", 1, CabinetType::CONSULTATION);
    Specialization cardiology("CARDIO", "Кардиолог", 30, true);
    Therapist therapist(make_employee(), Specialization("THER", "Терапевт", 30, false), nullptr);
    Doctor cardiologist(make_employee(), cardiology);
    WorkShift shift(Date(10, 11, 2026), TimeInterval(480, 600), &cabinet);
    therapist.get_schedule().add_shift(shift, Specialization("THER", "Терапевт", 30, false));
    cardiologist.get_schedule().add_shift(WorkShift(Date(10, 11, 2026), TimeInterval(480, 540), &cabinet), cardiology);
    Patient adult(make_person(Date(1, 1, 1990)), 1);
    Patient child(make_person(Date(1, 1, 2020)), 2);
    Date from(9, 11, 2026);
    BookingService booking;

    Appointment& first = booking.book(adult, therapist, from, nullptr);
    REQUIRE(first.get_appointment_id() == 1);
    REQUIRE(booking.find_by_id(1).get_patient() == &adult);
    REQUIRE_THROWS_AS(booking.find_by_id(99), NotFoundException);
    REQUIRE_THROWS_AS(booking.book(child, therapist, from, nullptr), NotQualifiedException);

    REQUIRE_THROWS_AS(booking.book(adult, cardiologist, from, nullptr), ReferralRequiredException);
    Referral wrong_target(1, 1, ReferralType::SPECIALIST, "NEURO", from);
    REQUIRE_THROWS_AS(booking.book(adult, cardiologist, from, &wrong_target), ReferralRequiredException);
    Referral referral(2, 1, ReferralType::SPECIALIST, "CARDIO", from);
    booking.book(adult, cardiologist, from, &referral);
    REQUIRE_FALSE(referral.is_valid_on(from));
    REQUIRE_THROWS_AS(booking.book(adult, cardiologist, from, &referral), ReferralRequiredException);

    booking.book(adult, therapist, from, nullptr);
    REQUIRE(booking.active_for(adult).size() == 3);
    REQUIRE_THROWS_AS(booking.book(adult, therapist, from, nullptr), AppointmentLimitExceededException);

    booking.cancel(1);
    REQUIRE(booking.active_for(adult).size() == 2);
    Appointment& moved = booking.reschedule(3, from);
    REQUIRE(moved.get_appointment_id() == 4);
    REQUIRE(booking.find_by_id(3).get_status() == AppointmentStatus::CANCELLED);
    REQUIRE(&booking.find_by_id(2) == booking.active_for(adult).front());

    Doctor dentist(make_employee(), Specialization("DENT", "Стоматолог", 30, false));
    REQUIRE_THROWS_AS(booking.book(child, dentist, from, nullptr), NoFreeSlotException);
}

TEST_CASE("Ticket")
{
    REQUIRE(Ticket("A-01", nullptr).get_number() == "A-01");
}

TEST_CASE("ElectronicQueue")
{
    Cabinet cabinet("101", 1, CabinetType::CONSULTATION);
    ElectronicQueue queue(&cabinet);
    REQUIRE_THROWS_AS(queue.call_next(), NotFoundException);
    queue.check_in(Ticket("A-01", nullptr));
    queue.check_in(Ticket("A-02", nullptr));
    REQUIRE(queue.position_of("A-02") == 2);
    REQUIRE_THROWS_AS(queue.position_of("A-03"), NotFoundException);
    REQUIRE(queue.call_next().get_number() == "A-01");
    REQUIRE(queue.position_of("A-02") == 1);
}
