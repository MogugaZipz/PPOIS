#include <sstream>
#include <string>

#include <gtest/gtest.h>

#include "error/InvalidDataException.h"
#include "value/Address.h"
#include "value/ContactInfo.h"
#include "value/GeoPoint.h"
#include "value/Money.h"
#include "value/Rating.h"
#include "value/TimeInterval.h"
#include "value/WorkingHours.h"

namespace
{

const delivery::Money kTen = delivery::Money::fromRubles(10);
const delivery::Money kFour = delivery::Money::fromRubles(4);

} // namespace

TEST(MoneyTest, FromRublesAndKopecks)
{
    const delivery::Money money = delivery::Money::fromRubles(12);
    EXPECT_EQ(money.kopecks(), 1200);
    EXPECT_EQ(delivery::Money::fromKopecks(250).kopecks(), 250);
    EXPECT_EQ(delivery::Money().kopecks(), 0);
}

TEST(MoneyTest, RejectsNegativeAmounts)
{
    EXPECT_THROW(delivery::Money::fromRubles(-1), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Money::fromKopecks(-5), delivery::InvalidDataException);
}

TEST(MoneyTest, Arithmetic)
{
    EXPECT_EQ(kTen.plus(kFour).kopecks(), 1400);
    EXPECT_EQ(kTen.minus(kFour).kopecks(), 600);
    EXPECT_EQ(kTen.minusOrZero(delivery::Money::fromRubles(100)).kopecks(), 0);
    EXPECT_THROW(kTen.minus(delivery::Money::fromRubles(100)), delivery::InvalidDataException);
}

TEST(MoneyTest, PercentOfRoundsUp)
{
    EXPECT_EQ(kTen.percentOf(10).kopecks(), 100);
    EXPECT_EQ(delivery::Money::fromKopecks(101).percentOf(50).kopecks(), 51);
    EXPECT_THROW(kTen.percentOf(101), delivery::InvalidDataException);
    EXPECT_THROW(kTen.percentOf(-1), delivery::InvalidDataException);
}

TEST(MoneyTest, ComparisonAndPrinting)
{
    EXPECT_TRUE(kFour < kTen);
    EXPECT_TRUE(kTen == delivery::Money::fromKopecks(1000));
    EXPECT_TRUE(kTen != kFour);
    EXPECT_TRUE(kTen.isZero() == false);
    EXPECT_TRUE(delivery::Money().isZero());
    std::ostringstream stream;
    stream << delivery::Money::fromKopecks(705);
    EXPECT_EQ(stream.str(), "7.05 руб.");
}

TEST(AddressTest, StoresFieldsAndValidates)
{
    const delivery::Address address("Минск", "Ленина", "12а", 34);
    EXPECT_EQ(address.city(), "Минск");
    EXPECT_EQ(address.street(), "Ленина");
    EXPECT_EQ(address.house(), "12а");
    EXPECT_EQ(address.apartment(), 34);
    EXPECT_TRUE(address.hasApartment());
    EXPECT_THROW(delivery::Address("", "Ленина", "1", 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Address("Минск", "", "1", 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Address("Минск", "Ленина", "", 0), delivery::InvalidDataException);
}

TEST(AddressTest, EqualityAndPrinting)
{
    const delivery::Address first("Минск", "Ленина", "12", 0);
    const delivery::Address same("Минск", "Ленина", "12", 0);
    const delivery::Address other("Минск", "Ленина", "14", 0);
    EXPECT_TRUE(first == same);
    EXPECT_TRUE(first != other);
    EXPECT_FALSE(first.hasApartment());
    std::ostringstream stream;
    stream << delivery::Address("Минск", "Ленина", "12", 5);
    EXPECT_NE(stream.str().find("кв. 5"), std::string::npos);
}

TEST(GeoPointTest, ValidatesRanges)
{
    EXPECT_NO_THROW(delivery::GeoPoint(0.0, 0.0));
    EXPECT_THROW(delivery::GeoPoint(91.0, 0.0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::GeoPoint(-91.0, 0.0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::GeoPoint(0.0, 181.0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::GeoPoint(0.0, -181.0), delivery::InvalidDataException);
}

TEST(GeoPointTest, DistanceAndEquality)
{
    const delivery::GeoPoint minsk(53.90, 27.55);
    const delivery::GeoPoint same(53.90, 27.55);
    const delivery::GeoPoint brest(52.10, 23.70);
    EXPECT_NEAR(minsk.distanceTo(minsk), 0.0, 0.001);
    EXPECT_NEAR(minsk.distanceTo(brest), 330.0, 20.0);
    EXPECT_TRUE(minsk == same);
    EXPECT_TRUE(minsk != brest);
    EXPECT_EQ(minsk.latitude(), 53.90);
    EXPECT_EQ(minsk.longitude(), 27.55);
}

TEST(TimeIntervalTest, ValidatesBoundaries)
{
    EXPECT_NO_THROW(delivery::TimeInterval(600, 1200));
    EXPECT_THROW(delivery::TimeInterval(-1, 10), delivery::InvalidDataException);
    EXPECT_THROW(delivery::TimeInterval(1440, 1440), delivery::InvalidDataException);
    EXPECT_THROW(delivery::TimeInterval(0, 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::TimeInterval(500, 500), delivery::InvalidDataException);
    EXPECT_THROW(delivery::TimeInterval(0, 1441), delivery::InvalidDataException);
}

TEST(TimeIntervalTest, ClosedIntervalIsAlwaysFalse)
{
    const delivery::TimeInterval closed;
    EXPECT_TRUE(closed.isClosed());
    EXPECT_EQ(closed.duration(), 0);
    EXPECT_FALSE(closed.contains(100));
    EXPECT_FALSE(closed.overlaps(delivery::TimeInterval(0, 100)));
}

TEST(TimeIntervalTest, ContainsAndOverlaps)
{
    const delivery::TimeInterval first(600, 720);
    EXPECT_EQ(first.duration(), 120);
    EXPECT_TRUE(first.contains(600));
    EXPECT_TRUE(first.contains(719));
    EXPECT_FALSE(first.contains(720));
    EXPECT_TRUE(first.overlaps(delivery::TimeInterval(700, 800)));
    EXPECT_FALSE(first.overlaps(delivery::TimeInterval(800, 900)));
    EXPECT_EQ(first.startMinutes(), 600);
    EXPECT_EQ(first.endMinutes(), 720);
}

TEST(TimeIntervalTest, Equality)
{
    const delivery::TimeInterval first(10, 20);
    EXPECT_TRUE(first == delivery::TimeInterval(10, 20));
    EXPECT_TRUE(first != delivery::TimeInterval(10, 30));
}

TEST(ContactInfoTest, ValidatesFormats)
{
    EXPECT_NO_THROW(delivery::ContactInfo("+375291234567", "a@b.com"));
    EXPECT_THROW(delivery::ContactInfo("12345", "a@b.com"), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ContactInfo("+37529123456a", "a@b.com"), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ContactInfo("+375291234567", "ab.com"), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ContactInfo("+375291234567", "@b.com"), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ContactInfo("+375291234567", "a@"), delivery::InvalidDataException);
}

TEST(ContactInfoTest, AccessorsAndEquality)
{
    const delivery::ContactInfo contact("+375291234567", "a@b.com");
    EXPECT_EQ(contact.phone(), "+375291234567");
    EXPECT_EQ(contact.email(), "a@b.com");
    EXPECT_TRUE(contact == delivery::ContactInfo("+375291234567", "a@b.com"));
    EXPECT_TRUE(contact != delivery::ContactInfo("+375297654321", "a@b.com"));
}

TEST(RatingTest, AverageRoundsToHalfStar)
{
    delivery::Rating rating;
    EXPECT_EQ(rating.count(), 0);
    EXPECT_DOUBLE_EQ(rating.average(), 0.0);
    rating.addVote(3);
    rating.addVote(4);
    EXPECT_EQ(rating.count(), 2);
    EXPECT_DOUBLE_EQ(rating.average(), 3.5);
    rating.addVote(5);
    EXPECT_DOUBLE_EQ(rating.average(), 4.0);
    EXPECT_THROW(rating.addVote(0), delivery::InvalidDataException);
    EXPECT_THROW(rating.addVote(6), delivery::InvalidDataException);
    EXPECT_TRUE(rating == rating);
    EXPECT_FALSE(rating != rating);
}

TEST(WorkingHoursTest, TracksWorkingDays)
{
    delivery::WorkingHours hours;
    EXPECT_EQ(hours.workingDayCount(), 0);
    hours.setDay(0, delivery::TimeInterval(600, 1200));
    hours.setDay(6, delivery::TimeInterval(600, 1200));
    EXPECT_EQ(hours.workingDayCount(), 2);
    EXPECT_TRUE(hours.isOpenAt(0, 700));
    EXPECT_FALSE(hours.isOpenAt(0, 1300));
    EXPECT_FALSE(hours.isOpenAt(1, 700));
    EXPECT_EQ(hours.day(0).startMinutes(), 600);
    EXPECT_THROW(hours.setDay(7, delivery::TimeInterval(600, 1200)), delivery::InvalidDataException);
    EXPECT_THROW(hours.setDay(-1, delivery::TimeInterval(600, 1200)), delivery::InvalidDataException);
    EXPECT_THROW(hours.day(9), delivery::InvalidDataException);
    EXPECT_THROW(hours.isOpenAt(9, 100), delivery::InvalidDataException);
    EXPECT_TRUE(hours == hours);
    EXPECT_FALSE(hours != hours);
}
