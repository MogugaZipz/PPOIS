#include "lab/lab.h"

LabResult::LabResult(const LabTest& test, double value, const Date& measured_on):
    test(test), value(value), measured_on(measured_on)
{
}

bool LabResult::is_abnormal() const
{
    return !test.is_within_norm(value);
}

std::string LabResult::interpretation() const
{
    if (!is_abnormal())
    {
        return "норма";
    }
    return value < test.get_norm_min() ? "понижен" : "повышен";
}

const LabTest& LabResult::get_test() const
{
    return test;
}
