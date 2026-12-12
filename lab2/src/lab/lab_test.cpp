#include "exceptions.h"
#include "lab/lab.h"

LabTest::LabTest(const std::string& code, const std::string& name, double norm_min, double norm_max):
    code(code), name(name), norm_min(norm_min), norm_max(norm_max)
{
    if (norm_min > norm_max)
    {
        throw InvalidDataException("Нижняя норма больше верхней");
    }
}

bool LabTest::is_within_norm(double value) const
{
    return value >= norm_min && value <= norm_max;
}

const std::string& LabTest::get_code() const
{
    return code;
}

double LabTest::get_norm_min() const
{
    return norm_min;
}
