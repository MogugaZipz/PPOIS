#include "value/ContactInfo.h"

#include <algorithm>
#include <cstddef>
#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr std::size_t kPhoneLength = 13;

void requireValidPhone(const std::string& phone)
{
    if (phone.length() != kPhoneLength || phone.substr(0, 4) != "+375")
    {
        throw InvalidDataException("Телефон должен быть в формате +375XXXXXXXXX");
    }
    const bool digitsOnly = std::all_of(phone.begin() + 4, phone.end(),
                                        [](char symbol) { return symbol >= '0' && symbol <= '9'; });
    if (!digitsOnly)
    {
        throw InvalidDataException("Телефон должен быть в формате +375XXXXXXXXX");
    }
}

void requireValidEmail(const std::string& email)
{
    const std::size_t at = email.find('@');
    if (at == std::string::npos || at == 0 || at + 1 == email.length())
    {
        throw InvalidDataException("Электронная почта должна содержать @");
    }
}

} // namespace

ContactInfo::ContactInfo(std::string phone, std::string email)
    : phone_(std::move(phone)),
      email_(std::move(email))
{
    requireValidPhone(phone_);
    requireValidEmail(email_);
}

const std::string& ContactInfo::phone() const
{
    return phone_;
}

const std::string& ContactInfo::email() const
{
    return email_;
}

bool ContactInfo::operator==(const ContactInfo& other) const
{
    return phone_ == other.phone_ && email_ == other.email_;
}

bool ContactInfo::operator!=(const ContactInfo& other) const
{
    return !(*this == other);
}

}
