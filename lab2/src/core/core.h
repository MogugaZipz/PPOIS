#ifndef CORE_H
#define CORE_H

#include <string>
#include "config.h"

class Date
{
public:
    Date(int day, int month, int year);

    static bool is_valid(int day, int month, int year);
    int days_until(const Date& other) const;

    int get_day() const;
    int get_month() const;
    int get_year() const;
    std::string to_string() const;
    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;

private:
    int day;
    int month;
    int year;

    static bool is_leap_year(int year);
    static int days_in_month(int month, int year);
    int to_day_number() const;
};

class TimeInterval
{
public:
    TimeInterval(int start_minute, int end_minute);

    bool overlaps(const TimeInterval& other) const;
    int duration_minutes() const;

    int get_start_minute() const;
    std::string to_string() const;

private:
    int start_minute;
    int end_minute;

    static std::string format_time(int minute_of_day);
};

class Address
{
public:
    Address(const std::string& street, const std::string& house, int apartment = config::NO_APARTMENT);

    bool is_on_street(const std::string& street_name) const;
    std::string to_string() const;

private:
    std::string street;
    std::string house;
    int apartment;
};

class ContactInfo
{
public:
    explicit ContactInfo(const std::string& phone, const std::string& email = "");

    static bool is_valid_phone(const std::string& phone);
    static bool is_valid_email(const std::string& email);

    const std::string& get_phone() const;

private:
    std::string phone;
    std::string email;
};

class Person
{
public:
    Person(const std::string& first_name, const std::string& last_name, const Date& birth_date,
           const Address& address, const ContactInfo& contacts);
    virtual ~Person() = default;

    int age_on(const Date& date) const;
    bool is_adult_on(const Date& date) const;

    std::string full_name() const;
    const Address& get_address() const;
    const ContactInfo& get_contacts() const;

private:
    std::string first_name;
    std::string last_name;
    Date birth_date;
    Address address;
    ContactInfo contacts;
};

#endif
