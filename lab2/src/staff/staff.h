#ifndef STAFF_H
#define STAFF_H

#include <set>
#include <string>
#include <vector>
#include "core/core.h"
#include "enums.h"
#include "scheduling/scheduling.h"

class Patient;
class District;
class Visit;
class VitalSigns;
class Medication;
class Prescription;
class Referral;
class Diagnosis;
class SickLeave;
class Vaccine;
class VaccinationRecord;
class Inventory;
class LabTest;
class LabResult;
class LabOrder;

class Specialization
{
public:
    Specialization(const std::string& code, const std::string& name, int slot_minutes, bool requires_referral);

    int slots_in(const TimeInterval& interval) const;

    const std::string& get_code() const;
    int get_slot_minutes() const;
    bool needs_referral() const;

private:
    std::string code;
    std::string name;
    int slot_minutes;
    bool requires_referral;
};

class Employee : public Person
{
public:
    Employee(const Person& person, int employee_id, const Date& hire_date, double monthly_rate);

    int years_of_service_on(const Date& date) const;
    double salary_with_seniority(const Date& date) const;

    int get_employee_id() const;

private:
    int employee_id;
    Date hire_date;
    double monthly_rate;
};

class Doctor : public Employee
{
public:
    Doctor(const Employee& employee, const Specialization& specialization);

    virtual bool can_treat(const Patient& patient, const Date& date) const;
    Visit start_visit(Appointment& appointment, const std::string& complaints, const VitalSigns& vitals) const;
    Prescription prescribe(const Patient& patient, const Medication& medication, const Date& date) const;
    Referral refer(Patient& patient, ReferralType type, const std::string& target_code, const Date& date) const;
    SickLeave open_sick_leave(Patient& patient, const Diagnosis& diagnosis, const Date& start, int days) const;

    const Specialization& get_specialization() const;
    Schedule& get_schedule();

private:
    Specialization specialization;
    Schedule schedule;

    static int next_document_id;
};

class Therapist : public Doctor
{
public:
    Therapist(const Employee& employee, const Specialization& specialization, District* district);

    bool can_treat(const Patient& patient, const Date& date) const override;
    bool is_responsible_for(const Patient& patient) const;

private:
    District* district;
};

class Pediatrician : public Doctor
{
public:
    Pediatrician(const Employee& employee, const Specialization& specialization, int max_patient_age);

    bool can_treat(const Patient& patient, const Date& date) const override;
    bool is_child(const Patient& patient, const Date& date) const;

private:
    int max_patient_age;
};

class Nurse : public Employee
{
public:
    Nurse(const Employee& employee, Cabinet* cabinet, bool vaccination_certified);

    VaccinationRecord vaccinate(Patient& patient, const Vaccine& vaccine, Inventory& inventory, const Date& date) const;
    void take_sample(LabOrder& order) const;

private:
    Cabinet* cabinet;
    bool vaccination_certified;
};

class Receptionist : public Employee
{
public:
    Receptionist(const Employee& employee, int window_number);

    Ticket issue_ticket(const Appointment& appointment);

private:
    int window_number;
    int tickets_issued;
};

class LabTechnician : public Employee
{
public:
    LabTechnician(const Employee& employee, const std::set<std::string>& certified_test_codes);

    bool is_certified_for(const LabTest& test) const;
    LabResult measure(const LabTest& test, double value, const Date& date) const;

private:
    std::set<std::string> certified_test_codes;
};

class Department
{
public:
    Department(const std::string& name, const std::vector<Cabinet*>& cabinets);

    void add_doctor(Doctor& doctor);
    std::vector<Doctor*> find_by_specialization(const std::string& code) const;

    const std::string& get_name() const;
    const std::vector<Doctor*>& get_doctors() const;

private:
    std::string name;
    std::vector<Doctor*> doctors;
    std::vector<Cabinet*> cabinets;
};

#endif
