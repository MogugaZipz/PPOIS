#include "treatment/treatment.h"

Diagnosis::Diagnosis(const Icd10Code& code, const std::string& description, bool chronic):
    code(code), description(description), chronic(chronic)
{
}

const Icd10Code& Diagnosis::get_code() const
{
    return code;
}
