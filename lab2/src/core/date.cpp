#include "core/core.h"
#include "exceptions.h"

Date::Date(int day, int month, int year): day(day), month(month), year(year)
{
    if (!is_valid(day, month, year))
    {
        throw InvalidDataException("Несуществующая дата");
    }
}

bool Date::is_valid(int day, int month, int year)
{
    bool year_ok = year >= config::MIN_YEAR && year <= config::MAX_YEAR;
    bool month_ok = month >= 1 && month <= config::MONTHS_IN_YEAR;
    return year_ok && month_ok && day >= 1 && day <= days_in_month(month, year);
}

int Date::days_until(const Date& other) const
{
    return other.to_day_number() - to_day_number();
}

int Date::get_day() const
{
    return day;
}

int Date::get_month() const
{
    return month;
}

int Date::get_year() const
{
    return year;
}

std::string Date::to_string() const
{
    return std::to_string(day) + "." + std::to_string(month) + "." + std::to_string(year);
}

bool Date::operator==(const Date& other) const
{
    return day == other.day && month == other.month && year == other.year;
}

bool Date::operator<(const Date& other) const
{
    return to_day_number() < other.to_day_number();
}

bool Date::is_leap_year(int year)
{
    bool regular_leap = year % config::LEAP_YEAR_STEP == 0 && year % config::CENTURY != 0;
    return regular_leap || year % config::LEAP_CENTURY_STEP == 0;
}

int Date::days_in_month(int month, int year)
{
    if (month == config::FEBRUARY && is_leap_year(year))
    {
        return config::DAYS_IN_MONTH[month - 1] + 1;
    }
    return config::DAYS_IN_MONTH[month - 1];
}

int Date::to_day_number() const
{
    int day_number = day;
    for (int current_year = config::MIN_YEAR; current_year < year; ++current_year)
    {
        day_number += is_leap_year(current_year) ? config::DAYS_IN_LEAP_YEAR : config::DAYS_IN_YEAR;
    }
    for (int current_month = 1; current_month < month; ++current_month)
    {
        day_number += days_in_month(current_month, year);
    }
    return day_number;
}
