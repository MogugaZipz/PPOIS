#ifndef PATIENTS_H
#define PATIENTS_H

#include <optional>
#include <string>
#include <vector>
#include "core/core.h"
#include "enums.h"
#include "pharmacy/pharmacy.h"
#include "treatment/treatment.h"

class Therapist;

class MedicalRecord
{
public:
    MedicalRecord(const Date& date, int doctor_id, const Diagnosis& diagnosis, const std::string& notes);

    const Diagnosis& get_diagnosis() const;

private:
    Date date;
    int doctor_id;
    Diagnosis diagnosis;
    std::string notes;
};

class MedicalCard
{
public:
    explicit MedicalCard(const std::string& card_number);

    void add_record(const MedicalRecord& record);
    void add_vaccination(const VaccinationRecord& record);
    const VaccinationRecord* last_vaccination(const Vaccine& vaccine) const;
    void add_referral(const Referral& referral);
    Referral& find_referral(int referral_id);
    void add_sick_leave(const SickLeave& sick_leave);
    SickLeave& find_sick_leave(const std::string& number);

    const std::vector<MedicalRecord>& get_records() const;

private:
    std::string card_number;
    std::vector<MedicalRecord> records;
    std::vector<VaccinationRecord> vaccinations;
    std::vector<Referral> referrals;
    std::vector<SickLeave> sick_leaves;
};

class Allergy
{
public:
    Allergy(const std::string& substance, AllergySeverity severity);

    bool affects(const Medication& medication) const;

    const std::string& get_substance() const;

private:
    std::string substance;
    AllergySeverity severity;
};

class InsurancePolicy
{
public:
    InsurancePolicy(const std::string& number, const std::string& company_name, const Date& valid_until,
                    double coverage_limit);

    bool is_valid_on(const Date& date) const;
    double remaining_coverage() const;
    double cover(double amount, const Date& date);

private:
    std::string number;
    std::string company_name;
    Date valid_until;
    double coverage_limit;
    double used_amount;
};

class Patient : public Person
{
public:
    Patient(const Person& person, int patient_id, BenefitCategory benefit_category = BenefitCategory::NONE,
            const std::optional<InsurancePolicy>& insurance = std::nullopt);

    bool is_allergic_to(const Medication& medication) const;
    void add_allergy(const Allergy& allergy);
    bool has_valid_insurance_on(const Date& date) const;

    int get_patient_id() const;
    MedicalCard& get_card();
    const MedicalCard& get_card() const;
    InsurancePolicy& get_insurance();
    BenefitCategory get_benefit_category() const;

private:
    int patient_id;
    MedicalCard card;
    std::optional<InsurancePolicy> insurance;
    std::vector<Allergy> allergies;
    BenefitCategory benefit_category;
};

class District
{
public:
    District(int number, const std::vector<std::string>& streets);

    bool serves(const Address& address) const;
    void assign_therapist(Therapist& therapist);

    Therapist* get_therapist() const;

private:
    int number;
    std::vector<std::string> streets;
    Therapist* therapist;
};

#endif
