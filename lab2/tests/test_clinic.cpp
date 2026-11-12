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
    Laboratory laboratory({LabTest("GLU", "Глюкоза", 3.3, 5.5)});
    PriceList price_list({MedicalService("US", "УЗИ", 100.0)});
    DiscountPolicy discounts({{BenefitCategory::PENSIONER, 30.0}});
    return Polyclinic("Поликлиника №1", {District(1, {"Сурганова"})}, laboratory, price_list, discounts);
}
}

TEST_CASE("Polyclinic")
{
    Polyclinic clinic = make_clinic();
    Patient& patient = clinic.register_patient(make_person("Сурганова"), BenefitCategory::NONE);
    REQUIRE(patient.get_patient_id() == 1);
    REQUIRE(&clinic.find_patient(1) == &patient);
    REQUIRE_THROWS_AS(clinic.find_patient(2), NotFoundException);
    REQUIRE_THROWS_AS(clinic.register_patient(make_person("Победителей"), BenefitCategory::NONE), NotFoundException);
    REQUIRE(clinic.therapist_for(patient) == nullptr);

    District& district = clinic.district_for(Address("Сурганова", "10"));
    Employee employee(make_person("Сурганова"), 7, Date(1, 9, 2010), 2000.0);
    Therapist therapist(employee, therapy, &district);
    district.assign_therapist(therapist);
    REQUIRE(clinic.therapist_for(patient) == &therapist);

    Department department("Терапевтическое", {});
    department.add_doctor(therapist);
    clinic.add_department(department);
    REQUIRE(&clinic.find_doctor(7) == &therapist);
    REQUIRE_THROWS_AS(clinic.find_doctor(8), NotFoundException);

    Invoice invoice(1, &patient);
    invoice.add_service(MedicalService("US", "УЗИ", 100.0));
    REQUIRE(clinic.pay(invoice, 150.0, PaymentMethod::CASH, today).change() == Approx(50.0));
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
