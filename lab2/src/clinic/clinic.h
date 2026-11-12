#ifndef CLINIC_H
#define CLINIC_H

#include <deque>
#include <map>
#include <optional>
#include <string>
#include <vector>
#include "billing/billing.h"
#include "lab/lab.h"
#include "patients/patients.h"
#include "pharmacy/pharmacy.h"
#include "scheduling/scheduling.h"
#include "staff/staff.h"

class Polyclinic
{
public:
    Polyclinic(const std::string& name, const std::vector<District>& districts, const Laboratory& laboratory,
               const PriceList& price_list, const DiscountPolicy& discounts);

    Patient& register_patient(const Person& person, BenefitCategory category,
                              const std::optional<InsurancePolicy>& insurance = std::nullopt);
    void add_department(const Department& department);
    District& district_for(const Address& address);
    Therapist* therapist_for(const Patient& patient);
    Patient& find_patient(int patient_id);
    Doctor& find_doctor(int employee_id);
    Payment pay(Invoice& invoice, double amount, PaymentMethod method, const Date& date);

    const std::vector<Department>& get_departments() const;
    const std::deque<Patient>& get_patients() const;
    const std::vector<Payment>& get_payments() const;

private:
    std::string name;
    std::vector<Department> departments;
    std::deque<Patient> patients;
    std::vector<District> districts;
    BookingService booking;
    Laboratory laboratory;
    Inventory inventory;
    PriceList price_list;
    DiscountPolicy discounts;
    std::vector<Payment> payments;
};

class ReportGenerator
{
public:
    explicit ReportGenerator(const Polyclinic& clinic);

    std::map<int, double> doctor_workload(const Date& date) const;
    std::map<std::string, int> diagnosis_frequency() const;
    double revenue() const;

private:
    const Polyclinic& clinic;
};

#endif
