#include <algorithm>
#include "staff/staff.h"

Employee::Employee(const Person& person, int employee_id, const Date& hire_date, double monthly_rate):
    Person(person), employee_id(employee_id), hire_date(hire_date), monthly_rate(monthly_rate)
{
}

int Employee::years_of_service_on(const Date& date) const
{
    int years = date.get_year() - hire_date.get_year();
    bool before_anniversary_month = date.get_month() < hire_date.get_month();
    bool before_anniversary_day = date.get_month() == hire_date.get_month() && date.get_day() < hire_date.get_day();
    if (before_anniversary_month || before_anniversary_day)
    {
        --years;
    }
    return years;
}

double Employee::salary_with_seniority(const Date& date) const
{
    double bonus_percent = years_of_service_on(date) * config::SENIORITY_BONUS_PERCENT_PER_YEAR;
    bonus_percent = std::min(bonus_percent, config::MAX_SENIORITY_BONUS_PERCENT);
    return monthly_rate * (1.0 + bonus_percent / config::PERCENT_BASE);
}

int Employee::get_employee_id() const
{
    return employee_id;
}
