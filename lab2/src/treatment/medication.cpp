#include "treatment/treatment.h"

Medication::Medication(const std::string& name, const std::string& active_substance, bool prescription_only):
    name(name), active_substance(active_substance), prescription_only(prescription_only)
{
}

bool Medication::contains(const std::string& substance) const
{
    return active_substance == substance;
}
