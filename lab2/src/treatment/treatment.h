#ifndef TREATMENT_H
#define TREATMENT_H

#include <string>
#include <vector>
#include "core/core.h"
#include "enums.h"

class Appointment;
class MedicalCard;
class MedicalRecord;

class Icd10Code
{
public:
    explicit Icd10Code(const std::string& code);

    static bool is_valid_format(const std::string& code);
    bool is_same_category(const Icd10Code& other) const;

    const std::string& get_code() const;

private:
    std::string code;
};

class Diagnosis
{
public:
    Diagnosis(const Icd10Code& code, const std::string& description, bool chronic);

    const Icd10Code& get_code() const;

private:
    Icd10Code code;
    std::string description;
    bool chronic;
};

class VitalSigns
{
public:
    VitalSigns(double temperature, int systolic, int diastolic, int pulse);

    bool has_fever() const;
    bool is_hypertensive() const;

private:
    double temperature;
    int systolic;
    int diastolic;
    int pulse;
};

class Visit
{
public:
    Visit(Appointment* appointment, const std::string& complaints, const VitalSigns& vitals);

    void add_diagnosis(const Diagnosis& diagnosis);
    MedicalRecord finish(MedicalCard& card, const Date& date, int doctor_id);

private:
    Appointment* appointment;
    std::string complaints;
    VitalSigns vitals;
    std::vector<Diagnosis> diagnoses;
};

class Medication
{
public:
    Medication(const std::string& name, const std::string& active_substance, bool prescription_only);

    bool contains(const std::string& substance) const;

private:
    std::string name;
    std::string active_substance;
    bool prescription_only;
};

class Prescription
{
public:
    Prescription(int prescription_id, int patient_id, const Medication& medication, const Date& issued_on);

    bool is_valid_on(const Date& date) const;
    void redeem(const Date& date);

private:
    int prescription_id;
    int patient_id;
    Medication medication;
    Date issued_on;
    bool redeemed;
};

class Referral
{
public:
    Referral(int referral_id, int patient_id, ReferralType type, const std::string& target_code, const Date& issued_on);

    bool is_valid_on(const Date& date) const;
    void use(const Date& date);

    int get_referral_id() const;
    int get_patient_id() const;
    ReferralType get_type() const;
    const std::string& get_target_code() const;

private:
    int referral_id;
    int patient_id;
    ReferralType type;
    std::string target_code;
    Date issued_on;
    bool used;
};

class SickLeave
{
public:
    SickLeave(const std::string& number, int patient_id, const Diagnosis& diagnosis, const Date& start_date, int days);

    void extend(int extra_days, bool commission_approved);
    void close();
    bool is_active_on(const Date& date) const;

    const std::string& get_number() const;

private:
    std::string number;
    int patient_id;
    Diagnosis diagnosis;
    Date start_date;
    int days;
    bool closed;
};

#endif
