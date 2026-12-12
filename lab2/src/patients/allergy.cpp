#include "patients/patients.h"

Allergy::Allergy(const std::string& substance, AllergySeverity severity): substance(substance), severity(severity)
{
}

bool Allergy::affects(const Medication& medication) const
{
    return medication.contains(substance);
}

const std::string& Allergy::get_substance() const
{
    return substance;
}
