#include "catch.hpp"
#include "exceptions.h"
#include "patients/patients.h"
#include "scheduling/scheduling.h"
#include "treatment/treatment.h"

TEST_CASE("Icd10Code")
{
    REQUIRE(Icd10Code::is_valid_format("J06"));
    REQUIRE(Icd10Code::is_valid_format("J06.9"));
    REQUIRE_FALSE(Icd10Code::is_valid_format("J6"));
    REQUIRE_FALSE(Icd10Code::is_valid_format("j06"));
    REQUIRE_FALSE(Icd10Code::is_valid_format("J06-9"));
    REQUIRE_THROWS_AS(Icd10Code("123"), InvalidDataException);

    Icd10Code code("J06.9");
    REQUIRE(code.get_code() == "J06.9");
    REQUIRE(code.is_same_category(Icd10Code("J06")));
    REQUIRE_FALSE(code.is_same_category(Icd10Code("J07.1")));
}

TEST_CASE("Diagnosis")
{
    Diagnosis diagnosis(Icd10Code("I10"), "Гипертензия", true);
    REQUIRE(diagnosis.get_code().get_code() == "I10");
}

TEST_CASE("VitalSigns")
{
    REQUIRE_FALSE(VitalSigns(36.6, 120, 80, 70).has_fever());
    REQUIRE(VitalSigns(38.2, 120, 80, 90).has_fever());
    REQUIRE_FALSE(VitalSigns(36.6, 120, 80, 70).is_hypertensive());
    REQUIRE(VitalSigns(36.6, 150, 80, 70).is_hypertensive());
    REQUIRE(VitalSigns(36.6, 120, 95, 70).is_hypertensive());
}

TEST_CASE("Visit")
{
    TimeSlot slot(Date(10, 11, 2026), TimeInterval(480, 500));
    Appointment appointment(1, nullptr, nullptr, &slot);
    appointment.mark_arrived();
    MedicalCard card("1");
    Visit visit(&appointment, "Кашель", VitalSigns(37.5, 120, 80, 80));
    REQUIRE_THROWS_AS(visit.finish(card, Date(10, 11, 2026), 5), InvalidDataException);

    visit.add_diagnosis(Diagnosis(Icd10Code("J06.9"), "ОРВИ", false));
    visit.finish(card, Date(10, 11, 2026), 5);
    REQUIRE(appointment.get_status() == AppointmentStatus::COMPLETED);
}

TEST_CASE("Medication")
{
    Medication medication("Амоксиклав", "амоксициллин", true);
    REQUIRE(medication.contains("амоксициллин"));
    REQUIRE_FALSE(medication.contains("ибупрофен"));
}

TEST_CASE("Prescription")
{
    Prescription prescription(1, 10, Medication("Нурофен", "ибупрофен", false), Date(1, 11, 2026));
    REQUIRE(prescription.is_valid_on(Date(1, 12, 2026)));
    REQUIRE_FALSE(prescription.is_valid_on(Date(2, 12, 2026)));
    REQUIRE_FALSE(prescription.is_valid_on(Date(31, 10, 2026)));

    prescription.redeem(Date(5, 11, 2026));
    REQUIRE_THROWS_AS(prescription.redeem(Date(5, 11, 2026)), DocumentNotValidException);
}

TEST_CASE("Referral")
{
    Referral referral(1, 10, ReferralType::SPECIALIST, "CARDIO", Date(1, 11, 2026));
    REQUIRE(referral.get_patient_id() == 10);
    REQUIRE(referral.get_type() == ReferralType::SPECIALIST);
    REQUIRE(referral.get_target_code() == "CARDIO");
    REQUIRE_THROWS_AS(referral.use(Date(1, 1, 2027)), DocumentNotValidException);

    referral.use(Date(20, 11, 2026));
    REQUIRE_FALSE(referral.is_valid_on(Date(20, 11, 2026)));
}

TEST_CASE("SickLeave")
{
    Diagnosis diagnosis(Icd10Code("J06.9"), "ОРВИ", false);
    REQUIRE_THROWS_AS(SickLeave("Б-1", 10, diagnosis, Date(1, 11, 2026), 0), InvalidDataException);

    SickLeave sick_leave("Б-1", 10, diagnosis, Date(1, 11, 2026), 5);
    REQUIRE(sick_leave.is_active_on(Date(5, 11, 2026)));
    REQUIRE_FALSE(sick_leave.is_active_on(Date(6, 11, 2026)));
    REQUIRE_FALSE(sick_leave.is_active_on(Date(31, 10, 2026)));

    sick_leave.extend(5, false);
    REQUIRE(sick_leave.is_active_on(Date(10, 11, 2026)));
    REQUIRE_THROWS_AS(sick_leave.extend(1, false), SickLeaveLimitExceededException);
    sick_leave.extend(3, true);
    REQUIRE(sick_leave.is_active_on(Date(13, 11, 2026)));

    sick_leave.close();
    REQUIRE_FALSE(sick_leave.is_active_on(Date(2, 11, 2026)));
    REQUIRE_THROWS_AS(sick_leave.extend(1, true), InvalidDataException);
}
