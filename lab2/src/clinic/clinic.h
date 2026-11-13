#ifndef CLINIC_H
#define CLINIC_H

#include <deque>
#include <map>
#include <memory>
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
    explicit Polyclinic(const std::string& name);

    Patient& register_patient(const Person& person, BenefitCategory category,
                              const std::optional<InsurancePolicy>& insurance = std::nullopt);
    District& add_district(const District& district);
    Department& add_department(const Department& department);
    District& district_for(const Address& address);
    Therapist* therapist_for(const Patient& patient);
    Patient& find_patient(int patient_id);
    Doctor& find_doctor(int employee_id);
    Cabinet& add_cabinet(const std::string& number, int floor, CabinetType type);
    Cabinet& find_cabinet(const std::string& number);
    ElectronicQueue& queue_of(const std::string& cabinet_number);
    Doctor& hire_doctor(std::unique_ptr<Doctor> doctor, const std::string& department_name);
    Therapist& hire_therapist(const Employee& employee, const Specialization& specialization,
                              const Address& district_address, const std::string& department_name);
    void hire_nurse(const Nurse& nurse);
    void hire_technician(const LabTechnician& technician);
    void hire_receptionist(const Receptionist& receptionist);
    Nurse& find_nurse(int employee_id);
    LabTechnician& find_technician(int employee_id);
    Receptionist& find_receptionist(int employee_id);
    void add_vaccine(const Vaccine& vaccine);
    const Vaccine& find_vaccine(const std::string& name) const;
    Ticket check_in(int appointment_id, int receptionist_id, const std::string& cabinet_number);
    Invoice create_invoice(int patient_id);
    Payment pay(Invoice& invoice, double amount, PaymentMethod method, const Date& date);

    BookingService& get_booking();
    Laboratory& get_laboratory();
    Inventory& get_inventory();
    PriceList& get_price_list();
    DiscountPolicy& get_discounts();
    const std::deque<Department>& get_departments() const;
    const std::deque<Patient>& get_patients() const;
    const std::vector<Payment>& get_payments() const;

private:
    std::string name;
    std::deque<Department> departments;
    std::deque<Patient> patients;
    std::deque<District> districts;
    std::map<std::string, Cabinet> cabinets;
    std::map<std::string, ElectronicQueue> queues;
    std::map<int, std::unique_ptr<Doctor>> doctors;
    std::map<int, Nurse> nurses;
    std::map<int, LabTechnician> technicians;
    std::map<int, Receptionist> receptionists;
    std::map<std::string, Vaccine> vaccines;
    int next_invoice_id;
    BookingService booking;
    Laboratory laboratory;
    Inventory inventory;
    PriceList price_list;
    DiscountPolicy discounts;
    std::vector<Payment> payments;

    Department& find_department(const std::string& name);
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
