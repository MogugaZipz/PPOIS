#include "exceptions.h"
#include "lab/lab.h"
#include "staff/staff.h"

LabTechnician::LabTechnician(const Employee& employee, const std::set<std::string>& certified_test_codes):
    Employee(employee), certified_test_codes(certified_test_codes)
{
}

bool LabTechnician::is_certified_for(const LabTest& test) const
{
    return certified_test_codes.count(test.get_code()) > 0;
}

LabResult LabTechnician::measure(const LabTest& test, double value, const Date& date) const
{
    if (!is_certified_for(test))
    {
        throw NotQualifiedException("Нет допуска к анализу " + test.get_code());
    }
    return LabResult(test, value, date);
}
