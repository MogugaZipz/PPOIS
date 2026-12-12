#include "core/core.h"
#include "exceptions.h"

Person::Person(const std::string& first_name, const std::string& last_name, const Date& birth_date,
               const Address& address, const ContactInfo& contacts):
    first_name(first_name), last_name(last_name), birth_date(birth_date), address(address), contacts(contacts)
{
    if (first_name.empty() || last_name.empty())
    {
        throw InvalidDataException("Имя и фамилия не могут быть пустыми");
    }
}

int Person::age_on(const Date& date) const
{
    int age = date.get_year() - birth_date.get_year();
    bool before_birthday_month = date.get_month() < birth_date.get_month();
    bool before_birthday_day = date.get_month() == birth_date.get_month() && date.get_day() < birth_date.get_day();
    if (before_birthday_month || before_birthday_day)
    {
        --age;
    }
    return age;
}

bool Person::is_adult_on(const Date& date) const
{
    return age_on(date) >= config::ADULT_AGE;
}

std::string Person::full_name() const
{
    return last_name + " " + first_name;
}

const Address& Person::get_address() const
{
    return address;
}

const ContactInfo& Person::get_contacts() const
{
    return contacts;
}
