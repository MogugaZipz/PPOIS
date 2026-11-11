#include <algorithm>
#include "exceptions.h"
#include "patients/patients.h"

InsurancePolicy::InsurancePolicy(const std::string& number, const std::string& company_name, const Date& valid_until,
                                 double coverage_limit):
    number(number), company_name(company_name), valid_until(valid_until), coverage_limit(coverage_limit),
    used_amount(0.0)
{
}

bool InsurancePolicy::is_valid_on(const Date& date) const
{
    return !(valid_until < date);
}

double InsurancePolicy::remaining_coverage() const
{
    return coverage_limit - used_amount;
}

double InsurancePolicy::cover(double amount, const Date& date)
{
    if (!is_valid_on(date))
    {
        throw DocumentNotValidException("Полис ДМС просрочен");
    }
    double covered = std::min(amount, remaining_coverage());
    used_amount += covered;
    return covered;
}
