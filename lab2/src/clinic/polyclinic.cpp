#include <string>
#include "clinic/clinic.h"
#include "exceptions.h"

Polyclinic::Polyclinic(const std::string& name, const std::vector<District>& districts, const Laboratory& laboratory,
                       const PriceList& price_list, const DiscountPolicy& discounts):
    name(name), districts(districts), laboratory(laboratory), price_list(price_list), discounts(discounts)
{
}

Patient& Polyclinic::register_patient(const Person& person, BenefitCategory category,
                                      const std::optional<InsurancePolicy>& insurance)
{
    district_for(person.get_address());
    int patient_id = static_cast<int>(patients.size()) + 1;
    patients.emplace_back(person, patient_id, category, insurance);
    return patients.back();
}

void Polyclinic::add_department(const Department& department)
{
    departments.push_back(department);
}

District& Polyclinic::district_for(const Address& address)
{
    for (District& district : districts)
    {
        if (district.serves(address))
        {
            return district;
        }
    }
    throw NotFoundException("Адрес не входит ни в один участок");
}

Therapist* Polyclinic::therapist_for(const Patient& patient)
{
    return district_for(patient.get_address()).get_therapist();
}

Patient& Polyclinic::find_patient(int patient_id)
{
    for (Patient& patient : patients)
    {
        if (patient.get_patient_id() == patient_id)
        {
            return patient;
        }
    }
    throw NotFoundException("Пациент не найден: " + std::to_string(patient_id));
}

Doctor& Polyclinic::find_doctor(int employee_id)
{
    for (const Department& department : departments)
    {
        for (Doctor* doctor : department.get_doctors())
        {
            if (doctor->get_employee_id() == employee_id)
            {
                return *doctor;
            }
        }
    }
    throw NotFoundException("Врач не найден: " + std::to_string(employee_id));
}

Payment Polyclinic::pay(Invoice& invoice, double amount, PaymentMethod method, const Date& date)
{
    Payment payment = Payment::process(invoice, amount, method, discounts, date);
    payments.push_back(payment);
    return payment;
}

const std::vector<Department>& Polyclinic::get_departments() const
{
    return departments;
}

const std::deque<Patient>& Polyclinic::get_patients() const
{
    return patients;
}

const std::vector<Payment>& Polyclinic::get_payments() const
{
    return payments;
}
