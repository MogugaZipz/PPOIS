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

const std::vector<MedicalRecord>& MedicalCard::get_records() const
{
    return records;
}
