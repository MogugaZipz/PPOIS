#ifndef CONFIG_H
#define CONFIG_H

#include <array>
#include <cstddef>

namespace config
{
constexpr int MIN_YEAR = 1900;
constexpr int MAX_YEAR = 2100;
constexpr int MONTHS_IN_YEAR = 12;
constexpr int FEBRUARY = 2;
constexpr std::array<int, MONTHS_IN_YEAR> DAYS_IN_MONTH = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
constexpr int DAYS_IN_YEAR = 365;
constexpr int DAYS_IN_LEAP_YEAR = 366;
constexpr int LEAP_YEAR_STEP = 4;
constexpr int CENTURY = 100;
constexpr int LEAP_CENTURY_STEP = 400;

constexpr int MINUTES_IN_HOUR = 60;
constexpr int MINUTES_IN_DAY = 24 * MINUTES_IN_HOUR;
constexpr int TWO_DIGIT_NUMBER = 10;

constexpr int NO_APARTMENT = 0;

constexpr const char* PHONE_PREFIX = "+375";
constexpr std::size_t PHONE_LENGTH = 13;
constexpr std::size_t OPERATOR_CODE_LENGTH = 2;
constexpr std::size_t OPERATOR_CODE_COUNT = 5;
constexpr std::array<const char*, OPERATOR_CODE_COUNT> OPERATOR_CODES = {"17", "25", "29", "33", "44"};

constexpr std::size_t ICD_CATEGORY_LENGTH = 3;
constexpr std::size_t ICD_FULL_LENGTH = 5;
constexpr char ICD_SEPARATOR = '.';

constexpr int ADULT_AGE = 18;
constexpr int MAX_ACTIVE_APPOINTMENTS = 3;
constexpr int DOCUMENT_VALID_DAYS = 30;
constexpr int SICK_LEAVE_DOCTOR_LIMIT_DAYS = 10;
constexpr const char* SICK_LEAVE_PREFIX = "Б-";
constexpr double FEVER_THRESHOLD_C = 37.0;
constexpr int HYPERTENSION_SYSTOLIC = 140;
constexpr int HYPERTENSION_DIASTOLIC = 90;
constexpr double SENIORITY_BONUS_PERCENT_PER_YEAR = 1.0;
constexpr double MAX_SENIORITY_BONUS_PERCENT = 20.0;
constexpr double MAX_DISCOUNT_PERCENT = 50.0;
constexpr double PERCENT_BASE = 100.0;
}

#endif
