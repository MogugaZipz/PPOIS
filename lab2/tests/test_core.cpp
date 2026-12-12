#include "catch.hpp"
#include "core/core.h"
#include "exceptions.h"

TEST_CASE("Date")
{
    REQUIRE(Date::is_valid(29, 2, 2024));
    REQUIRE(Date::is_valid(29, 2, 2000));
    REQUIRE_FALSE(Date::is_valid(29, 2, 1900));
    REQUIRE_FALSE(Date::is_valid(31, 4, 2026));
    REQUIRE_FALSE(Date::is_valid(1, 13, 2026));
    REQUIRE_FALSE(Date::is_valid(1, 1, 1800));
    REQUIRE_THROWS_AS(Date(0, 1, 2026), InvalidDataException);

    Date date(8, 11, 2026);
    REQUIRE(date.get_day() == 8);
    REQUIRE(date.get_month() == 11);
    REQUIRE(date.get_year() == 2026);
    REQUIRE(date.to_string() == "8.11.2026");
    REQUIRE(Date(1, 1, 2024).days_until(Date(1, 1, 2025)) == 366);
    REQUIRE(Date(1, 3, 2026).days_until(Date(28, 2, 2026)) == -1);
    REQUIRE(date == Date(8, 11, 2026));
    REQUIRE(date < Date(9, 11, 2026));
    REQUIRE_FALSE(Date(9, 11, 2026) < date);
}

TEST_CASE("TimeInterval")
{
    TimeInterval morning(540, 780);
    REQUIRE(morning.get_start_minute() == 540);
    REQUIRE(morning.duration_minutes() == 240);
    REQUIRE(morning.to_string() == "9:00-13:00");
    REQUIRE(TimeInterval(545, 600).to_string() == "9:05-10:00");
    REQUIRE(morning.overlaps(TimeInterval(700, 900)));
    REQUIRE_FALSE(morning.overlaps(TimeInterval(780, 900)));
    REQUIRE_THROWS_AS(TimeInterval(600, 600), InvalidDataException);
    REQUIRE_THROWS_AS(TimeInterval(-1, 600), InvalidDataException);
    REQUIRE_THROWS_AS(TimeInterval(600, 2000), InvalidDataException);
}

TEST_CASE("Address")
{
    Address flat("Независимости", "4", 12);
    REQUIRE(flat.is_on_street("Независимости"));
    REQUIRE_FALSE(flat.is_on_street("Победителей"));
    REQUIRE(flat.to_string() == "Независимости, 4, кв. 12");
    REQUIRE(Address("Победителей", "10").to_string() == "Победителей, 10");
    REQUIRE_THROWS_AS(Address("", "4"), InvalidDataException);
    REQUIRE_THROWS_AS(Address("Независимости", "4", -1), InvalidDataException);
}

TEST_CASE("ContactInfo")
{
    REQUIRE(ContactInfo::is_valid_phone("+375291234567"));
    REQUIRE_FALSE(ContactInfo::is_valid_phone("+375991234567"));
    REQUIRE_FALSE(ContactInfo::is_valid_phone("+37529123456"));
    REQUIRE_FALSE(ContactInfo::is_valid_phone("+375291234a67"));
    REQUIRE(ContactInfo::is_valid_email("ivan@mail.by"));
    REQUIRE_FALSE(ContactInfo::is_valid_email("ivanmail.by"));
    REQUIRE_FALSE(ContactInfo::is_valid_email("@mail.by"));
    REQUIRE_FALSE(ContactInfo::is_valid_email("ivan@mail."));

    REQUIRE(ContactInfo("+375291234567").get_phone() == "+375291234567");
    REQUIRE_THROWS_AS(ContactInfo("123"), InvalidDataException);
    REQUIRE_THROWS_AS(ContactInfo("+375291234567", "wrong"), InvalidDataException);
}

TEST_CASE("Person")
{
    Person person("Иван", "Петров", Date(15, 6, 2008), Address("Независимости", "4"), ContactInfo("+375291234567"));
    REQUIRE(person.full_name() == "Петров Иван");
    REQUIRE(person.get_address().is_on_street("Независимости"));
    REQUIRE(person.get_contacts().get_phone() == "+375291234567");
    REQUIRE(person.age_on(Date(14, 6, 2026)) == 17);
    REQUIRE(person.age_on(Date(1, 3, 2026)) == 17);
    REQUIRE(person.age_on(Date(15, 6, 2026)) == 18);
    REQUIRE_FALSE(person.is_adult_on(Date(14, 6, 2026)));
    REQUIRE(person.is_adult_on(Date(15, 6, 2026)));
    REQUIRE_THROWS_AS(Person("", "Петров", Date(1, 1, 2000), Address("Независимости", "4"), ContactInfo("+375291234567")),
                      InvalidDataException);
}
