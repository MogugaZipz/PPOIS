#include "exceptions.h"
#include "treatment/treatment.h"

Prescription::Prescription(int prescription_id, int patient_id, const Medication& medication, const Date& issued_on):
    prescription_id(prescription_id), patient_id(patient_id), medication(medication), issued_on(issued_on),
    redeemed(false)
{
}

bool Prescription::is_valid_on(const Date& date) const
{
    int days_passed = issued_on.days_until(date);
    return !redeemed && days_passed >= 0 && days_passed <= config::DOCUMENT_VALID_DAYS;
}

void Prescription::redeem(const Date& date)
{
    if (!is_valid_on(date))
    {
        throw DocumentNotValidException("Рецепт просрочен или уже отоварен");
    }
    redeemed = true;
}
