#include "exceptions.h"
#include "treatment/treatment.h"

Referral::Referral(int referral_id, int patient_id, ReferralType type, const std::string& target_code,
                   const Date& issued_on):
    referral_id(referral_id), patient_id(patient_id), type(type), target_code(target_code), issued_on(issued_on),
    used(false)
{
}

bool Referral::is_valid_on(const Date& date) const
{
    int days_passed = issued_on.days_until(date);
    return !used && days_passed >= 0 && days_passed <= config::DOCUMENT_VALID_DAYS;
}

void Referral::use(const Date& date)
{
    if (!is_valid_on(date))
    {
        throw DocumentNotValidException("Направление просрочено или уже использовано");
    }
    used = true;
}

int Referral::get_referral_id() const
{
    return referral_id;
}

int Referral::get_patient_id() const
{
    return patient_id;
}

ReferralType Referral::get_type() const
{
    return type;
}

const std::string& Referral::get_target_code() const
{
    return target_code;
}
