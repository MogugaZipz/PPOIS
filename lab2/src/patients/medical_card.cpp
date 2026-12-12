#include <string>
#include "exceptions.h"
#include "patients/patients.h"

MedicalCard::MedicalCard(const std::string& card_number): card_number(card_number)
{
}

void MedicalCard::add_record(const MedicalRecord& record)
{
    records.push_back(record);
}

void MedicalCard::add_vaccination(const VaccinationRecord& record)
{
    vaccinations.push_back(record);
}

const VaccinationRecord* MedicalCard::last_vaccination(const Vaccine& vaccine) const
{
    const VaccinationRecord* last = nullptr;
    for (const VaccinationRecord& record : vaccinations)
    {
        bool same_vaccine = record.get_vaccine().get_name() == vaccine.get_name();
        if (same_vaccine && (last == nullptr || record.get_dose_number() > last->get_dose_number()))
        {
            last = &record;
        }
    }
    return last;
}

void MedicalCard::add_referral(const Referral& referral)
{
    referrals.push_back(referral);
}

Referral& MedicalCard::find_referral(int referral_id)
{
    for (Referral& referral : referrals)
    {
        if (referral.get_referral_id() == referral_id)
        {
            return referral;
        }
    }
    throw NotFoundException("Направление не найдено: " + std::to_string(referral_id));
}

void MedicalCard::add_sick_leave(const SickLeave& sick_leave)
{
    sick_leaves.push_back(sick_leave);
}

SickLeave& MedicalCard::find_sick_leave(const std::string& number)
{
    for (SickLeave& sick_leave : sick_leaves)
    {
        if (sick_leave.get_number() == number)
        {
            return sick_leave;
        }
    }
    throw NotFoundException("Больничный не найден: " + number);
}

const std::vector<MedicalRecord>& MedicalCard::get_records() const
{
    return records;
}
