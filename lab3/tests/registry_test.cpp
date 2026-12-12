#include <string>

#include <gtest/gtest.h>

#include "error/DuplicateCustomerException.h"
#include "error/InvalidDataException.h"
#include "helpers.h"
#include "order/PromoCode.h"
#include "registry/CourierRegistry.h"
#include "registry/CustomerRegistry.h"
#include "registry/PromoRegistry.h"
#include "registry/RestaurantRegistry.h"

TEST(CustomerRegistryTest, RegistersAndFindsByPhone)
{
    delivery::CustomerRegistry registry;
    EXPECT_EQ(registry.size(), 0);
    registry.registerCustomer(delivery::testing::makeCustomer("Иван"));
    EXPECT_EQ(registry.size(), 1);
    EXPECT_NE(registry.findByPhone("+375291234567"), nullptr);
    EXPECT_EQ(registry.findByPhone("+375290000000"), nullptr);
    EXPECT_TRUE(registry.containsPhone("+375291234567"));
    EXPECT_FALSE(registry.containsPhone("+375290000000"));
    EXPECT_THROW(registry.registerCustomer(nullptr), delivery::InvalidDataException);
    EXPECT_THROW(registry.registerCustomer(delivery::testing::makeCustomer("Друг")),
                 delivery::DuplicateCustomerException);
    registry.clear();
    EXPECT_EQ(registry.size(), 0);
}

TEST(RestaurantRegistryTest, RegistersAndFindsByName)
{
    delivery::RestaurantRegistry registry;
    registry.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    EXPECT_EQ(registry.size(), 1);
    EXPECT_NE(registry.findByName("Вкусно"), nullptr);
    EXPECT_EQ(registry.findByName("Другой"), nullptr);
    EXPECT_EQ(registry.deliveringTo(delivery::GeoPoint(53.91, 27.56)).size(), 1);
    EXPECT_EQ(registry.deliveringTo(delivery::GeoPoint(55.0, 30.0)).size(), 0);
    EXPECT_THROW(registry.registerRestaurant(nullptr), delivery::InvalidDataException);
    EXPECT_THROW(registry.registerRestaurant(delivery::testing::makeRestaurant("Вкусно")),
                 delivery::InvalidDataException);
    registry.clear();
    EXPECT_EQ(registry.size(), 0);
}

TEST(CourierRegistryTest, RegistersAndFindsFree)
{
    delivery::CourierRegistry registry;
    const std::shared_ptr<delivery::Courier> courier = delivery::testing::makeCourier("Алексей");
    registry.registerCourier(courier);
    EXPECT_EQ(registry.size(), 1);
    EXPECT_EQ(registry.availableCouriers().size(), 1);
    EXPECT_NE(registry.findByName("Алексей"), nullptr);
    EXPECT_EQ(registry.findByName("Марина"), nullptr);
    courier->setStatus(delivery::CourierStatus::Delivering);
    EXPECT_EQ(registry.availableCouriers().size(), 0);
    EXPECT_THROW(registry.registerCourier(nullptr), delivery::InvalidDataException);
    EXPECT_THROW(registry.registerCourier(delivery::testing::makeCourier("Алексей")),
                 delivery::InvalidDataException);
    registry.clear();
    EXPECT_EQ(registry.size(), 0);
}

TEST(PromoRegistryTest, AddsAndFindsByCode)
{
    delivery::PromoRegistry registry;
    registry.addPromo(delivery::PromoCode("WELCOME", 10, 1500, 2));
    EXPECT_EQ(registry.size(), 1);
    EXPECT_NE(registry.findByCode("WELCOME"), nullptr);
    EXPECT_EQ(registry.findByCode("MISSING"), nullptr);
    EXPECT_EQ(const_cast<const delivery::PromoRegistry&>(registry).findByCode("WELCOME"),
              registry.findByCode("WELCOME"));
    EXPECT_THROW(registry.addPromo(delivery::PromoCode("WELCOME", 10, 1500, 2)),
                 delivery::InvalidDataException);
    registry.clear();
    EXPECT_EQ(registry.size(), 0);
}
