#include <string>

#include <gtest/gtest.h>

#include "delivery/CourierAssignment.h"
#include "delivery/DeliveryRoute.h"
#include "delivery/DeliveryStop.h"
#include "delivery/DeliveryTracking.h"
#include "delivery/DeliveryZone.h"
#include "error/InvalidDataException.h"
#include "helpers.h"
#include "value/Money.h"

TEST(DeliveryZoneTest, StoresAndChecksContainment)
{
    const delivery::DeliveryZone zone("центр", delivery::GeoPoint(53.90, 27.55), 10.0,
                                      delivery::Money::fromRubles(4));
    EXPECT_EQ(zone.name(), "центр");
    EXPECT_DOUBLE_EQ(zone.radiusKm(), 10.0);
    EXPECT_EQ(zone.fee().kopecks(), 400);
    EXPECT_DOUBLE_EQ(zone.center().latitude(), 53.90);
    EXPECT_TRUE(zone.contains(delivery::GeoPoint(53.91, 27.56)));
    EXPECT_FALSE(zone.contains(delivery::GeoPoint(55.0, 30.0)));
    EXPECT_THROW(delivery::DeliveryZone("", delivery::GeoPoint(0, 0), 1.0,
                                        delivery::Money::fromRubles(1)),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::DeliveryZone("x", delivery::GeoPoint(0, 0), 0.0,
                                        delivery::Money::fromRubles(1)),
                 delivery::InvalidDataException);
    EXPECT_TRUE(zone == delivery::DeliveryZone("центр", delivery::GeoPoint(53.90, 27.55), 10.0,
                                               delivery::Money::fromRubles(4)));
    EXPECT_TRUE(zone != delivery::DeliveryZone("спальные", delivery::GeoPoint(53.90, 27.55), 10.0,
                                               delivery::Money::fromRubles(4)));
}

TEST(DeliveryStopTest, StoresPointAndTime)
{
    const delivery::DeliveryStop stop(delivery::GeoPoint(53.9, 27.5), 700);
    EXPECT_DOUBLE_EQ(stop.point().latitude(), 53.9);
    EXPECT_EQ(stop.plannedMinute(), 700);
    EXPECT_TRUE(stop == delivery::DeliveryStop(delivery::GeoPoint(53.9, 27.5), 700));
    EXPECT_TRUE(stop != delivery::DeliveryStop(delivery::GeoPoint(53.9, 27.5), 800));
}

TEST(DeliveryRouteTest, MeasuresLengthAndTime)
{
    delivery::DeliveryRoute route("ORD-1",
                                  {delivery::DeliveryStop(delivery::GeoPoint(53.90, 27.55), 700),
                                   delivery::DeliveryStop(delivery::GeoPoint(53.91, 27.56), 730)});
    EXPECT_EQ(route.orderNumber(), "ORD-1");
    EXPECT_EQ(route.stopCount(), 2);
    EXPECT_GT(route.lengthKm(), 0.0);
    EXPECT_EQ(route.estimatedMinutes(60.0), 2);
    EXPECT_THROW(route.estimatedMinutes(0.0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::DeliveryRoute("", {delivery::DeliveryStop(delivery::GeoPoint(0, 0), 0),
                                              delivery::DeliveryStop(delivery::GeoPoint(1, 1), 1)}),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::DeliveryRoute("ORD-1", {delivery::DeliveryStop(delivery::GeoPoint(0, 0), 0)}),
                 delivery::InvalidDataException);
    EXPECT_TRUE(route == delivery::DeliveryRoute(
                             "ORD-1",
                             {delivery::DeliveryStop(delivery::GeoPoint(53.90, 27.55), 700),
                              delivery::DeliveryStop(delivery::GeoPoint(53.91, 27.56), 730)}));
    EXPECT_TRUE(route != delivery::DeliveryRoute(
                             "ORD-2",
                             {delivery::DeliveryStop(delivery::GeoPoint(53.90, 27.55), 700),
                              delivery::DeliveryStop(delivery::GeoPoint(53.91, 27.56), 730)}));
}

TEST(CourierAssignmentTest, PaysAtLeastMinimum)
{
    const std::shared_ptr<delivery::Courier> courier = delivery::testing::makeCourier("Алексей");
    delivery::CourierAssignment assignment("ORD-1", courier, 5, delivery::Money::fromRubles(3));
    EXPECT_EQ(assignment.orderNumber(), "ORD-1");
    EXPECT_EQ(assignment.payoutPercent(), 5);
    EXPECT_EQ(assignment.courierPtr()->name(), "Алексей");
    EXPECT_FALSE(assignment.isCompleted());
    EXPECT_EQ(assignment.minimumPayout().kopecks(), 300);
    EXPECT_EQ(assignment.payoutFor(delivery::Money::fromRubles(100)).kopecks(), 500);
    EXPECT_EQ(assignment.payoutFor(delivery::Money::fromRubles(20)).kopecks(), 300);
    EXPECT_EQ(assignment.payoutFor(delivery::Money::fromRubles(5)).kopecks(), 300);
    courier->assignToDelivery();
    assignment.complete(delivery::Money::fromRubles(100));
    EXPECT_TRUE(assignment.isCompleted());
    EXPECT_EQ(courier->earnings().kopecks(), 500);
    EXPECT_THROW(delivery::CourierAssignment("ORD-1", nullptr, 5, delivery::Money::fromRubles(3)),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::CourierAssignment("", courier, 5, delivery::Money::fromRubles(3)),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::CourierAssignment("ORD-1", courier, 0, delivery::Money::fromRubles(3)),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::CourierAssignment("ORD-1", courier, 51, delivery::Money::fromRubles(3)),
                 delivery::InvalidDataException);
}

TEST(DeliveryTrackingTest, RecordsEvents)
{
    delivery::DeliveryTracking tracking("ORD-1");
    EXPECT_EQ(tracking.orderNumber(), "ORD-1");
    EXPECT_EQ(tracking.eventCount(), 0);
    EXPECT_THROW(tracking.lastEvent(), delivery::InvalidDataException);
    tracking.addEvent("Заказ передан курьеру", 700);
    tracking.addEvent("Курьер забрал заказ", 720);
    EXPECT_EQ(tracking.eventCount(), 2);
    EXPECT_EQ(tracking.lastEvent().description, "Курьер забрал заказ");
    EXPECT_EQ(tracking.events().front().atMinute, 700);
    EXPECT_THROW(tracking.addEvent("", 700), delivery::InvalidDataException);
    EXPECT_THROW(delivery::DeliveryTracking(""), delivery::InvalidDataException);
}
