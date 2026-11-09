#include <algorithm>
#include <cctype>
#include "core/core.h"
#include "exceptions.h"

ContactInfo::ContactInfo(const std::string& phone, const std::string& email): phone(phone), email(email)
{
    if (!is_valid_phone(phone) || (!email.empty() && !is_valid_email(email)))
    {
        throw InvalidDataException("Некорректные контакты");
    }
}

bool ContactInfo::is_valid_phone(const std::string& phone)
{
    const std::string prefix = config::PHONE_PREFIX;
    if (phone.size() != config::PHONE_LENGTH || phone.compare(0, prefix.size(), prefix) != 0)
    {
        return false;
    }
    std::string digits = phone.substr(prefix.size());
    std::string operator_code = digits.substr(0, config::OPERATOR_CODE_LENGTH);
    const auto& codes = config::OPERATOR_CODES;
    bool all_digits = std::all_of(digits.begin(), digits.end(), [](unsigned char symbol) { return std::isdigit(symbol); });
    bool known_operator = std::find(codes.begin(), codes.end(), operator_code) != codes.end();
    return all_digits && known_operator;
}

bool ContactInfo::is_valid_email(const std::string& email)
{
    std::size_t at_position = email.find('@');
    if (at_position == std::string::npos || at_position == 0)
    {
        return false;
    }
    std::size_t dot_position = email.find('.', at_position);
    return dot_position != std::string::npos && dot_position > at_position + 1 && dot_position + 1 < email.size();
}

const std::string& ContactInfo::get_phone() const
{
    return phone;
}
