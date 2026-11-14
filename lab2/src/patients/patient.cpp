#include <string>
#include "exceptions.h"
#include "patients/patients.h"

Patient::Patient(const Person& person, int patient_id, BenefitCategory benefit_category,
                 const std::optional<InsurancePolicy>& insurance):
    Person(person), patient_id(patient_id), card(std::to_string(patient_id)), insurance(insurance),
    benefit_category(benefit_category)
{
}

bool Patient::is_allergic_to(const Medication& medication) const
{
    for (const Allergy& allergy : allergies)
    {
        if (allergy.affects(medication))
        {
            return true;
        }
    }
    return false;
}

void Patient::add_allergy(const Allergy& allergy)
{
    for (const Allergy& existing : allergies)
    {
        if (existing.get_substance() == allergy.get_substance())
        {
            return;
        }
    }
    allergies.push_back(allergy);
}

bool Patient::has_valid_insurance_on(const Date& date) const
{
    return insurance.has_value() && insurance->is_valid_on(date);
}

int Patient::get_patient_id() const
{
    return patient_id;
}

MedicalCard& Patient::get_card()
{
    return card;
}

const MedicalCard& Patient::get_card() const
{
    return card;
}

InsurancePolicy& Patient::get_insurance()
{
    if (!insurance.has_value())
    {
        throw NotFoundException("У пациента нет полиса ДМС");
    }
    return *insurance;
}

BenefitCategory Patient::get_benefit_category() const
{
    return benefit_category;
}
