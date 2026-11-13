#include "catch.hpp"
#include "exceptions.h"
#include "lab/lab.h"
#include "patients/patients.h"
#include "pharmacy/pharmacy.h"
#include "staff/staff.h"
#include "treatment/treatment.h"

namespace
{
Person make_person(const Date& birth_date, const std::string& street)
{
    return Person("Анна", "Иванова", birth_date, Address(street, "4"), ContactInfo("+375291234567"));
}

Employee make_employee()
{
    return Employee(make_person(Date(1, 5, 1980), "Сурганова"), 7, Date(1, 9, 2010), 2000.0);
}

const Specialization therapy("THER", "Терапевт", 20, false);
const Specialization cardiology("CARDIO", "Кардиолог", 30, true);
}

TEST_CASE("Specialization")
{
    REQUIRE(therapy.get_code() == "THER");
    REQUIRE(therapy.get_slot_minutes() == 20);
    REQUIRE(therapy.slots_in(TimeInterval(480, 550)) == 3);
    REQUIRE_THROWS_AS(Specialization("THER", "Терапевт", 0, false), InvalidDataException);
}

TEST_CASE("Employee")
{
    Employee employee = make_employee();
    REQUIRE(employee.years_of_service_on(Date(31, 8, 2026)) == 15);
    REQUIRE(employee.years_of_service_on(Date(1, 9, 2026)) == 16);
    REQUIRE(employee.years_of_service_on(Date(1, 1, 2027)) == 16);
    REQUIRE(employee.salary_with_seniority(Date(1, 9, 2026)) == Approx(2320.0));
    REQUIRE(employee.salary_with_seniority(Date(1, 9, 2040)) == Approx(2400.0));
}

TEST_CASE("Doctor")
{
    Doctor cardiologist(make_employee(), cardiology);
    Patient patient(make_person(Date(1, 1, 1990), "Сурганова"), 3);
    patient.add_allergy(Allergy("ибупрофен", AllergySeverity::SEVERE));
    Date today(10, 11, 2026);
    REQUIRE(cardiologist.can_treat(patient, today));
    REQUIRE(cardiologist.get_specialization().get_code() == "CARDIO");

    REQUIRE_THROWS_AS(cardiologist.prescribe(patient, Medication("Нурофен", "ибупрофен", false), today),
                      AllergyConflictException);
    Medication aspirin("Аспирин", "ацетилсалициловая кислота", false);
    Prescription prescription = cardiologist.prescribe(patient, aspirin, today);
    REQUIRE(prescription.is_valid_on(today));

    Referral referral = cardiologist.refer(patient, ReferralType::LAB, "CBC", today);
    REQUIRE(patient.get_card().find_referral(referral.get_referral_id()).get_patient_id() == 3);

    Diagnosis diagnosis(Icd10Code("I10"), "Гипертензия", true);
    SickLeave sick_leave = cardiologist.open_sick_leave(patient, diagnosis, today, 5);
    REQUIRE(patient.get_card().find_sick_leave(sick_leave.get_number()).is_active_on(today));
    REQUIRE_THROWS_AS(cardiologist.open_sick_leave(patient, diagnosis, today, 11), SickLeaveLimitExceededException);

    TimeSlot slot(today, TimeInterval(480, 510));
    Appointment appointment(1, &patient, &cardiologist, &slot);
    REQUIRE_THROWS_AS(cardiologist.start_visit(appointment, "Головная боль", VitalSigns(36.6, 150, 95, 80)),
                      InvalidDataException);
    appointment.mark_arrived();
    Visit visit = cardiologist.start_visit(appointment, "Головная боль", VitalSigns(36.6, 150, 95, 80));
    visit.add_diagnosis(diagnosis);
    visit.finish(patient.get_card(), today, 7);
    REQUIRE(appointment.get_status() == AppointmentStatus::COMPLETED);
}

TEST_CASE("Therapist")
{
    District district(1, {"Сурганова"});
    Therapist therapist(make_employee(), therapy, &district);
    district.assign_therapist(therapist);
    Date today(10, 11, 2026);
    Patient adult(make_person(Date(1, 1, 1990), "Сурганова"), 1);
    Patient child(make_person(Date(1, 1, 2020), "Победителей"), 2);
    REQUIRE(therapist.can_treat(adult, today));
    REQUIRE_FALSE(therapist.can_treat(child, today));
    REQUIRE(therapist.is_responsible_for(adult));
    REQUIRE_FALSE(therapist.is_responsible_for(child));
    REQUIRE_FALSE(Therapist(make_employee(), therapy, nullptr).is_responsible_for(adult));
}

TEST_CASE("Pediatrician")
{
    Pediatrician pediatrician(make_employee(), Specialization("PED", "Педиатр", 20, false), config::ADULT_AGE);
    Date today(10, 11, 2026);
    REQUIRE(pediatrician.can_treat(Patient(make_person(Date(1, 1, 2020), "Сурганова"), 1), today));
    REQUIRE_FALSE(pediatrician.is_child(Patient(make_person(Date(1, 1, 1990), "Сурганова"), 2), today));
}

TEST_CASE("Nurse")
{
    Vaccine hepatitis("Гепатит B", 3, 30);
    Inventory inventory;
    inventory.add_item(StockItem("Гепатит B", 2, 0));
    Patient patient(make_person(Date(1, 1, 1990), "Сурганова"), 1);
    Nurse nurse(make_employee(), nullptr, true);

    Nurse uncertified_nurse(make_employee(), nullptr, false);
    REQUIRE_THROWS_AS(uncertified_nurse.vaccinate(patient, hepatitis, inventory, Date(1, 10, 2026)),
                      NotQualifiedException);
    REQUIRE(nurse.vaccinate(patient, hepatitis, inventory, Date(1, 10, 2026)).get_dose_number() == 1);
    REQUIRE_THROWS_AS(nurse.vaccinate(patient, hepatitis, inventory, Date(20, 10, 2026)), VaccinationIntervalException);
    REQUIRE(nurse.vaccinate(patient, hepatitis, inventory, Date(1, 11, 2026)).get_dose_number() == 2);
    REQUIRE_THROWS_AS(nurse.vaccinate(patient, hepatitis, inventory, Date(1, 12, 2026)), InsufficientStockException);

    LabOrder order(1, {LabTest("GLU", "Глюкоза", 3.3, 5.5)});
    nurse.take_sample(order);
    REQUIRE_THROWS_AS(nurse.take_sample(order), InvalidDataException);
}

TEST_CASE("Receptionist")
{
    Receptionist receptionist(make_employee(), 3);
    REQUIRE(receptionist.issue_ticket(Appointment(1, nullptr, nullptr, nullptr)).get_number() == "3-1");
    REQUIRE(receptionist.issue_ticket(Appointment(2, nullptr, nullptr, nullptr)).get_number() == "3-2");
}

TEST_CASE("LabTechnician")
{
    LabTest glucose("GLU", "Глюкоза", 3.3, 5.5);
    LabTest hemoglobin("HGB", "Гемоглобин", 120.0, 160.0);
    LabTechnician technician(make_employee(), {"GLU"});
    REQUIRE(technician.is_certified_for(glucose));
    REQUIRE(technician.measure(glucose, 7.0, Date(10, 11, 2026)).is_abnormal());
    REQUIRE_THROWS_AS(technician.measure(hemoglobin, 140.0, Date(10, 11, 2026)), NotQualifiedException);
}

TEST_CASE("Department")
{
    Department department("Терапевтическое", {});
    Doctor therapist(make_employee(), therapy);
    Doctor cardiologist(make_employee(), cardiology);
    department.add_doctor(therapist);
    department.add_doctor(therapist);
    department.add_doctor(cardiologist);
    REQUIRE(department.find_by_specialization("THER").size() == 1);
    REQUIRE(department.find_by_specialization("CARDIO").front() == &cardiologist);
    REQUIRE(department.find_by_specialization("PED").empty());
}
