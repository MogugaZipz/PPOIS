#include "patients/patients.h"

District::District(int number, const std::vector<std::string>& streets):
    number(number), streets(streets), therapist(nullptr)
{
}

bool District::serves(const Address& address) const
{
    for (const std::string& street : streets)
    {
        if (address.is_on_street(street))
        {
            return true;
        }
    }
    return false;
}

void District::assign_therapist(Therapist& therapist)
{
    this->therapist = &therapist;
}

Therapist* District::get_therapist() const
{
    return therapist;
}
