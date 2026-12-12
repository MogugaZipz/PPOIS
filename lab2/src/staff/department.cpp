#include <algorithm>
#include "staff/staff.h"

Department::Department(const std::string& name, const std::vector<Cabinet*>& cabinets): name(name), cabinets(cabinets)
{
}

void Department::add_doctor(Doctor& doctor)
{
    bool already_added = std::find(doctors.begin(), doctors.end(), &doctor) != doctors.end();
    if (!already_added)
    {
        doctors.push_back(&doctor);
    }
}

std::vector<Doctor*> Department::find_by_specialization(const std::string& code) const
{
    std::vector<Doctor*> result;
    for (Doctor* doctor : doctors)
    {
        if (doctor->get_specialization().get_code() == code)
        {
            result.push_back(doctor);
        }
    }
    return result;
}

const std::string& Department::get_name() const
{
    return name;
}

const std::vector<Doctor*>& Department::get_doctors() const
{
    return doctors;
}
