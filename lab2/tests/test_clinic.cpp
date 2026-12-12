#include <memory>
#include "catch.hpp"
#include "clinic/clinic.h"
#include "exceptions.h"

namespace
{
const Date today(10, 11, 2026);
const Specialization therapy("THER", "Терапевт", 30, false);

Person make_person(const std::string& street)
{
    return Person("Анна", "Иванова", Date(1, 1, 1990), Address(street, "4"), ContactInfo("+375291234567"));
}

Polyclinic make_clinic()
{
    Polyclinic clinic("Поликлиника №1");
    clinic.add_district(District(1, {"Сурганова"}));
    clinic.get_discounts().set_discount(BenefitCategory::PENSIONER, 30.0);
    return clinic;
}
}

TEST_CASE("Polyclinic")
{
    Polyclinic clinic = make_clinic();
    Patient& patient = clinic.register_patient(make_person("Сурганова"), BenefitCategory::NONE);
    REQUIRE(&clinic.find_patient(1) == &patient);
    REQUIRE_THROWS_AS(clinic.find_patient(2), NotFoundException);
    REQUIRE_THROWS_AS(clinic.register_patient(make_person("Победителей"), BenefitCategory::NONE), NotFoundException);
    REQUIRE(clinic.therapist_for(patient) == nullptr);

    Employee employee(make_person("Сурганова"), 7, Date(1, 9, 2010), 2000.0);
    Address district_address("Сурганова", "1");
    clinic.add_department(Department("Терапевтическое", {}));
    REQUIRE_THROWS_AS(clinic.hire_therapist(employee, therapy, district_address, "Хирургия"), NotFoundException);
    Therapist& therapist = clinic.hire_therapist(employee, therapy, district_address, "Терапевтическое");
    REQUIRE(clinic.therapist_for(patient) == &therapist);
    REQUIRE(&clinic.find_doctor(7) == &therapist);
    REQUIRE_THROWS_AS(clinic.hire_doctor(std::make_unique<Doctor>(employee, therapy), "Терапевтическое"),
                      InvalidDataException);
    REQUIRE_THROWS_AS(clinic.find_doctor(8), NotFoundException);

    Cabinet& cabinet = clinic.add_cabinet("101", 1, CabinetType::CONSULTATION);
    REQUIRE(&clinic.find_cabinet("101") == &cabinet);
    REQUIRE_THROWS_AS(clinic.add_cabinet("101", 2, CabinetType::LAB), InvalidDataException);
    REQUIRE_THROWS_AS(clinic.find_cabinet("999"), NotFoundException);
    REQUIRE_THROWS_AS(clinic.queue_of("999"), NotFoundException);

    Employee assistant(make_person("Сурганова"), 9, Date(1, 9, 2015), 1500.0);
    clinic.hire_nurse(Nurse(assistant, &cabinet, true));
    clinic.hire_technician(LabTechnician(assistant, {"GLU"}));
    clinic.hire_receptionist(Receptionist(assistant, 2));
    REQUIRE_THROWS_AS(clinic.hire_nurse(Nurse(assistant, &cabinet, true)), InvalidDataException);
    REQUIRE_THROWS_AS(clinic.hire_technician(LabTechnician(assistant, {})), InvalidDataException);
    REQUIRE_THROWS_AS(clinic.hire_receptionist(Receptionist(assistant, 3)), InvalidDataException);
    REQUIRE(clinic.find_technician(9).is_certified_for(LabTest("GLU", "Глюкоза", 3.3, 5.5)));
    REQUIRE_THROWS_AS(clinic.find_nurse(1), NotFoundException);
    REQUIRE_THROWS_AS(clinic.find_technician(1), NotFoundException);
    REQUIRE_THROWS_AS(clinic.find_receptionist(1), NotFoundException);

    clinic.add_vaccine(Vaccine("Грипп", 1, 0));
    REQUIRE(clinic.find_vaccine("Грипп").get_doses_required() == 1);
    REQUIRE_THROWS_AS(clinic.add_vaccine(Vaccine("Грипп", 2, 0)), InvalidDataException);
    REQUIRE_THROWS_AS(clinic.find_vaccine("Корь"), NotFoundException);

    therapist.get_schedule().add_shift(WorkShift(today, TimeInterval(480, 540), &cabinet), therapy);
    Appointment& appointment = clinic.get_booking().book(patient, therapist, today, nullptr);
    REQUIRE(clinic.check_in(appointment.get_appointment_id(), 9, "101").get_number() == "2-1");
    REQUIRE(clinic.queue_of("101").position_of("2-1") == 1);
    REQUIRE(clinic.find_nurse(9).get_employee_id() == 9);

    Invoice invoice = clinic.create_invoice(1);
    invoice.add_service(MedicalService("US", "УЗИ", 100.0));
    REQUIRE(clinic.pay(invoice, 150.0, PaymentMethod::CASH, today).change() == Approx(50.0));
    REQUIRE(clinic.create_invoice(1).get_invoice_id() == 2);
    REQUIRE(clinic.get_payments().size() == 1);
}

TEST_CASE("ReportGenerator")
{
    Polyclinic clinic = make_clinic();
    Patient& patient = clinic.register_patient(make_person("Сурганова"), BenefitCategory::PENSIONER);
    patient.get_card().add_record(MedicalRecord(today, 7, Diagnosis(Icd10Code("J06.9"), "ОРВИ", false), "Кашель"));
    patient.get_card().add_record(MedicalRecord(today, 7, Diagnosis(Icd10Code("J06.9"), "ОРВИ", false), "Насморк"));

    Employee employee(make_person("Сурганова"), 7, Date(1, 9, 2010), 2000.0);
    Doctor doctor(employee, therapy);
    Cabinet cabinet("101", 1, CabinetType::CONSULTATION);
    doctor.get_schedule().add_shift(WorkShift(today, TimeInterval(480, 540), &cabinet), therapy);
    doctor.get_schedule().find_free_slot(today)->book();
    Department department("Терапевтическое", {});
    department.add_doctor(doctor);
    clinic.add_department(department);

    Invoice invoice(1, &patient);
    invoice.add_service(MedicalService("US", "УЗИ", 100.0));
    clinic.pay(invoice, 100.0, PaymentMethod::CARD, today);

    ReportGenerator report(clinic);
    REQUIRE(report.doctor_workload(today).at(7) == Approx(0.5));
    REQUIRE(report.diagnosis_frequency().at("J06.9") == 2);
    REQUIRE(report.revenue() == Approx(70.0));
}
