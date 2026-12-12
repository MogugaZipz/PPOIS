#include "billing/billing.h"

MedicalService::MedicalService(const std::string& code, const std::string& name, double price):
    code(code), name(name), price(price)
{
}

const std::string& MedicalService::get_code() const
{
    return code;
}

double MedicalService::get_price() const
{
    return price;
}
