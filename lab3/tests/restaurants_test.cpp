#include <string>

#include <gtest/gtest.h>

#include "delivery/DeliveryZone.h"
#include "error/DishNotFoundException.h"
#include "error/InvalidDataException.h"
#include "error/OutOfDeliveryZoneException.h"
#include "helpers.h"
#include "restaurants/Kitchen.h"
#include "restaurants/KitchenStation.h"
#include "restaurants/Restaurant.h"
#include "restaurants/Review.h"
#include "value/Money.h"

TEST(KitchenStationTest, TracksCapacity)
{
    delivery::KitchenStation station(delivery::StationType::Grill, 2);
    EXPECT_EQ(station.type(), delivery::StationType::Grill);
    EXPECT_EQ(station.capacity(), 2);
    EXPECT_EQ(station.busyCount(), 0);
    EXPECT_EQ(station.freeCount(), 2);
    EXPECT_TRUE(station.hasFreePlace());
    station.occupy();
    EXPECT_EQ(station.freeCount(), 1);
    station.occupy();
    EXPECT_FALSE(station.hasFreePlace());
    EXPECT_THROW(station.occupy(), delivery::InvalidDataException);
    station.release();
    station.release();
    EXPECT_THROW(station.release(), delivery::InvalidDataException);
    EXPECT_THROW(delivery::KitchenStation(delivery::StationType::Grill, 0),
                 delivery::InvalidDataException);
}

TEST(KitchenTest, AcceptsAndCompletesOrders)
{
    delivery::Kitchen kitchen;
    EXPECT_EQ(kitchen.queueLength(), 0);
    kitchen.addStation(delivery::KitchenStation(delivery::StationType::Grill, 3));
    kitchen.acceptOrder("ORD-1", 2, delivery::StationType::Grill);
    EXPECT_EQ(kitchen.queueLength(), 1);
    EXPECT_EQ(kitchen.totalBusy(), 2);
    kitchen.completeOrder("ORD-1", delivery::StationType::Grill);
    EXPECT_EQ(kitchen.queueLength(), 0);
    EXPECT_EQ(kitchen.totalBusy(), 0);
    EXPECT_THROW(kitchen.completeOrder("ORD-1", delivery::StationType::Grill),
                 delivery::InvalidDataException);
}

TEST(KitchenTest, RejectsBadOrders)
{
    delivery::Kitchen kitchen;
    EXPECT_THROW(kitchen.acceptOrder("ORD-1", 1, delivery::StationType::Oven),
                 delivery::InvalidDataException);
    kitchen.addStation(delivery::KitchenStation(delivery::StationType::Oven, 1));
    EXPECT_THROW(kitchen.acceptOrder("ORD-1", 0, delivery::StationType::Oven),
                 delivery::InvalidDataException);
    EXPECT_THROW(kitchen.acceptOrder("ORD-1", 2, delivery::StationType::Oven),
                 delivery::InvalidDataException);
    EXPECT_THROW(kitchen.addStation(delivery::KitchenStation(delivery::StationType::Oven, 5)),
                 delivery::InvalidDataException);
    EXPECT_NE(kitchen.findStation(delivery::StationType::Oven), nullptr);
    EXPECT_EQ(kitchen.findStation(delivery::StationType::Fryer), nullptr);
    EXPECT_EQ(kitchen.stations().size(), 1);
}

TEST(ReviewTest, StoresAndValidates)
{
    const delivery::Review review("Иван", 5, "Отлично");
    EXPECT_EQ(review.authorName(), "Иван");
    EXPECT_EQ(review.stars(), 5);
    EXPECT_EQ(review.text(), "Отлично");
    EXPECT_TRUE(review.hasText());
    EXPECT_THROW(delivery::Review("", 5, ""), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Review("Иван", 0, ""), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Review("Иван", 6, ""), delivery::InvalidDataException);
    EXPECT_FALSE(delivery::Review("Иван", 3, "").hasText());
    EXPECT_TRUE(review == delivery::Review("Иван", 5, "Отлично"));
    EXPECT_TRUE(review != delivery::Review("Иван", 4, "Отлично"));
}

TEST(RestaurantTest, ValidatesName)
{
    EXPECT_THROW(delivery::Restaurant("", delivery::Address("Минск", "а", "1", 0),
                                      delivery::GeoPoint(53.9, 27.55), delivery::WorkingHours()),
                 delivery::InvalidDataException);
}

TEST(RestaurantTest, StatusAndOpenHours)
{
    const std::shared_ptr<delivery::Restaurant> restaurant = delivery::testing::makeRestaurant("Вкусно");
    EXPECT_EQ(restaurant->name(), "Вкусно");
    EXPECT_EQ(restaurant->status(), delivery::RestaurantStatus::Open);
    EXPECT_TRUE(restaurant->isOpenAt(0, 700));
    restaurant->pause();
    EXPECT_EQ(restaurant->status(), delivery::RestaurantStatus::Paused);
    EXPECT_FALSE(restaurant->isOpenAt(0, 700));
    restaurant->setStatus(delivery::RestaurantStatus::Closed);
    EXPECT_EQ(restaurant->status(), delivery::RestaurantStatus::Closed);
    restaurant->open();
    EXPECT_TRUE(restaurant->isOpenAt(6, 1000));
    EXPECT_FALSE(restaurant->isOpenAt(0, 500));
    EXPECT_EQ(restaurant->address().city(), "Минск");
    EXPECT_DOUBLE_EQ(restaurant->location().latitude(), 53.90);
    EXPECT_EQ(restaurant->hours().workingDayCount(), 7);
}

TEST(RestaurantTest, MenuAndCombos)
{
    const std::shared_ptr<delivery::Restaurant> restaurant = delivery::testing::makeRestaurant("Вкусно");
    EXPECT_EQ(restaurant->menu().size(), 2);
    restaurant->removeDish("Паста");
    EXPECT_EQ(restaurant->menu().size(), 1);
    EXPECT_THROW(restaurant->removeDish("Паста"), delivery::DishNotFoundException);
    delivery::ComboOffer combo("Сет", 10);
    combo.addDish(delivery::testing::makeDish("Ролл", 10));
    restaurant->addCombo(combo);
    EXPECT_EQ(restaurant->combos().size(), 1);
    restaurant->menu().findItem("Пирог с орехами")->markSoldOut();
    EXPECT_EQ(restaurant->menu().availableCount(), 0);
}

TEST(RestaurantTest, ZonesAndDeliveryFee)
{
    const std::shared_ptr<delivery::Restaurant> restaurant = delivery::testing::makeRestaurant("Вкусно");
    EXPECT_EQ(restaurant->zones().size(), 1);
    EXPECT_TRUE(restaurant->deliversTo(delivery::GeoPoint(53.91, 27.56)));
    EXPECT_EQ(restaurant->deliveryFeeFor(delivery::GeoPoint(53.91, 27.56)).kopecks(), 400);
    EXPECT_FALSE(restaurant->deliversTo(delivery::GeoPoint(55.0, 30.0)));
    EXPECT_THROW(restaurant->deliveryFeeFor(delivery::GeoPoint(55.0, 30.0)),
                 delivery::OutOfDeliveryZoneException);
    EXPECT_THROW(restaurant->addZone(delivery::DeliveryZone(
                                        "город", delivery::GeoPoint(53.9, 27.5), 5.0,
                                        delivery::Money::fromRubles(3))),
                 delivery::InvalidDataException);
}

TEST(RestaurantTest, ReviewsAndRating)
{
    const std::shared_ptr<delivery::Restaurant> restaurant = delivery::testing::makeRestaurant("Вкусно");
    restaurant->addReview(delivery::Review("Иван", 5, ""));
    restaurant->addReview(delivery::Review("Ольга", 4, ""));
    EXPECT_EQ(restaurant->reviews().size(), 2);
    EXPECT_EQ(restaurant->rating().count(), 2);
    EXPECT_DOUBLE_EQ(restaurant->rating().average(), 4.5);
    EXPECT_EQ(restaurant->kitchen().queueLength(), 0);
    EXPECT_TRUE(static_cast<const delivery::Restaurant&>(*restaurant).kitchen().stations().empty());
    EXPECT_TRUE(*restaurant == *delivery::testing::makeRestaurant("Вкусно"));
    EXPECT_FALSE(*restaurant == *delivery::testing::makeRestaurant("Другой"));
}
