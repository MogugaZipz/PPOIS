#include "catch.hpp"
#include "exceptions.h"
#include "patients/patients.h"

namespace
{
Person make_person()
{
    return Person("Иван", "Петров", Date(1, 5, 1980), Address("Независимости", "4"), ContactInfo("+375291234567"));
}
}

TEST_CASE("MedicalRecord")
{
    MedicalCard card("1");
    card.add_record(MedicalRecord(Date(10, 11, 2026), 5, Diagnosis(Icd10Code("J06.9"), "ОРВИ", false), "Кашель"));
    REQUIRE(card.last_vaccination(Vaccine("Грипп", 1, 0)) == nullptr);
}

TEST_CASE("MedicalCard")
{
    Vaccine hepatitis("Гепатит B", 3, 30);
    MedicalCard card("1");
    card.add_vaccination(VaccinationRecord(hepatitis, Date(1, 10, 2026), 2));
    card.add_vaccination(VaccinationRecord(hepatitis, Date(1, 9, 2026), 1));
    card.add_vaccination(VaccinationRecord(Vaccine("Грипп", 1, 0), Date(5, 10, 2026), 1));
    REQUIRE(card.last_vaccination(hepatitis)->get_dose_number() == 2);
    REQUIRE(card.last_vaccination(Vaccine("Корь", 2, 30)) == nullptr);

    card.add_referral(Referral(5, 1, ReferralType::LAB, "GLU", Date(1, 10, 2026)));
    card.add_sick_leave(SickLeave("Б-6", 1, Diagnosis(Icd10Code("J11"), "Грипп", false), Date(1, 10, 2026), 3));
    REQUIRE(card.find_referral(5).get_target_code() == "GLU");
    REQUIRE(card.find_sick_leave("Б-6").is_active_on(Date(2, 10, 2026)));
    REQUIRE_THROWS_AS(card.find_referral(9), NotFoundException);
    REQUIRE_THROWS_AS(card.find_sick_leave("Б-9"), NotFoundException);
}

TEST_CASE("Allergy")
{
    Allergy allergy("ибупрофен", AllergySeverity::SEVERE);
    REQUIRE(allergy.get_substance() == "ибупрофен");
    REQUIRE(allergy.affects(Medication("Нурофен", "ибупрофен", false)));
    REQUIRE_FALSE(allergy.affects(Medication("Парацетамол", "парацетамол", false)));
}

TEST_CASE("InsurancePolicy")
{
    InsurancePolicy policy("ДМС-1", "Белгосстрах", Date(31, 12, 2026), 100.0);
    REQUIRE(policy.is_valid_on(Date(31, 12, 2026)));
    REQUIRE_FALSE(policy.is_valid_on(Date(1, 1, 2027)));
    REQUIRE(policy.cover(60.0, Date(10, 11, 2026)) == Approx(60.0));
    REQUIRE(policy.cover(60.0, Date(10, 11, 2026)) == Approx(40.0));
    REQUIRE(policy.remaining_coverage() == Approx(0.0));
    REQUIRE_THROWS_AS(policy.cover(10.0, Date(1, 1, 2027)), DocumentNotValidException);
}

TEST_CASE("Patient")
{
    Patient patient(make_person(), 1);
    REQUIRE(patient.full_name() == "Петров Иван");
    REQUIRE_FALSE(patient.has_valid_insurance_on(Date(10, 11, 2026)));
    REQUIRE_THROWS_AS(patient.get_insurance(), NotFoundException);

    Medication nurofen("Нурофен", "ибупрофен", false);
    REQUIRE_FALSE(patient.is_allergic_to(nurofen));
    patient.add_allergy(Allergy("ибупрофен", AllergySeverity::MILD));
    patient.add_allergy(Allergy("ибупрофен", AllergySeverity::SEVERE));
    REQUIRE(patient.is_allergic_to(nurofen));

    InsurancePolicy policy("ДМС-1", "Белгосстрах", Date(31, 12, 2026), 100.0);
    Patient insured(make_person(), 2, BenefitCategory::PENSIONER, policy);
    REQUIRE(insured.has_valid_insurance_on(Date(10, 11, 2026)));
    REQUIRE(insured.get_insurance().remaining_coverage() == Approx(100.0));
    REQUIRE_FALSE(insured.has_valid_insurance_on(Date(1, 1, 2027)));
}

TEST_CASE("District")
{
    District district(1, {"Независимости", "Сурганова"});
    REQUIRE(district.serves(Address("Сурганова", "10")));
    REQUIRE_FALSE(district.serves(Address("Победителей", "1")));
}
