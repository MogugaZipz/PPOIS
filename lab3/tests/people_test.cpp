#include <string>

#include <gtest/gtest.h>

#include "error/InvalidDataException.h"
#include "helpers.h"
#include "menu/AllergenInfo.h"
#include "people/CorporateCustomer.h"
#include "people/Courier.h"
#include "people/Customer.h"
#include "people/Vehicle.h"
#include "value/Money.h"

TEST(VehicleTest, StoresAndValidates)
{
    const delivery::Vehicle car(delivery::VehicleType::Car, 40.0, "А123ВС-1");
    EXPECT_EQ(car.type(), delivery::VehicleType::Car);
    EXPECT_DOUBLE_EQ(car.maxWeightKg(), 40.0);
    EXPECT_EQ(car.plate(), "А123ВС-1");
    EXPECT_TRUE(car.canCarry(30.0));
    EXPECT_FALSE(car.canCarry(50.0));
    EXPECT_THROW(delivery::Vehicle(delivery::VehicleType::Car, 0.0, ""), delivery::InvalidDataException);
    EXPECT_TRUE(car == delivery::Vehicle(delivery::VehicleType::Car, 40.0, "А123ВС-1"));
    EXPECT_TRUE(car != delivery::Vehicle(delivery::VehicleType::Car, 40.0, ""));
}

TEST(CustomerTest, StoresFieldsAndValidates)
{
    const std::shared_ptr<delivery::Customer> customer = delivery::testing::makeCustomer("Иван");
    EXPECT_EQ(customer->name(), "Иван");
    EXPECT_EQ(customer->contact().phone(), "+375291234567");
    EXPECT_EQ(customer->address().street(), "Загородная");
    EXPECT_DOUBLE_EQ(customer->location().latitude(), 53.91);
    EXPECT_TRUE(customer->allergies().isEmpty());
    EXPECT_EQ(customer->completedOrders(), 0);
    EXPECT_THROW(
        delivery::Customer("", delivery::ContactInfo("+375291234567", "a@b.com"),
                           delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(0, 0),
                           delivery::AllergenInfo()),
        delivery::InvalidDataException);
}

TEST(CustomerTest, AllergyConflict)
{
    delivery::Customer nutsAllergic(
        "Иван", delivery::ContactInfo("+375291234567", "a@b.com"),
        delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(0, 0),
        delivery::AllergenInfo({delivery::Allergen::Nuts}));
    EXPECT_TRUE(nutsAllergic.hasAllergyConflict(
        delivery::AllergenInfo({delivery::Allergen::Nuts, delivery::Allergen::Fish})));
    EXPECT_FALSE(nutsAllergic.hasAllergyConflict(
        delivery::AllergenInfo({delivery::Allergen::Fish})));
}

TEST(CustomerTest, LoyaltyDiscountSteps)
{
    std::shared_ptr<delivery::Customer> customer = delivery::testing::makeCustomer("Иван");
    for (int index = 0; index < 5; ++index)
    {
        customer->recordCompletedOrder();
    }
    EXPECT_EQ(customer->completedOrders(), 5);
    EXPECT_EQ(customer->loyaltyDiscountPercent(), 2);
    for (int index = 0; index < 45; ++index)
    {
        customer->recordCompletedOrder();
    }
    EXPECT_EQ(customer->loyaltyDiscountPercent(), 10);
    customer->addLoyaltyPoints(30);
    EXPECT_EQ(customer->loyaltyPoints(), 30);
    EXPECT_TRUE(*customer == *delivery::testing::makeCustomer("Иван"));
    EXPECT_FALSE(*customer == *delivery::testing::makeCorporate());
}

TEST(CorporateCustomerTest, ContractDiscountWins)
{
    const std::shared_ptr<delivery::CorporateCustomer> corporate = delivery::testing::makeCorporate();
    EXPECT_EQ(corporate->companyName(), "ООО Ромашка");
    EXPECT_EQ(corporate->contractDiscountPercent(), 15);
    EXPECT_EQ(corporate->monthlyLimitKopecks(), 500000);
    EXPECT_EQ(corporate->loyaltyDiscountPercent(), 15);
    EXPECT_EQ(corporate->spentThisMonthKopecks(), 0);
    EXPECT_THROW(
        delivery::CorporateCustomer(
            "Ольга", delivery::ContactInfo("+375297654321", "o@c.com"),
            delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(0, 0),
            delivery::AllergenInfo(), "", 15, 500000),
        delivery::InvalidDataException);
    EXPECT_THROW(
        delivery::CorporateCustomer(
            "Ольга", delivery::ContactInfo("+375297654321", "o@c.com"),
            delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(0, 0),
            delivery::AllergenInfo(), "ООО", 31, 500000),
        delivery::InvalidDataException);
    EXPECT_THROW(
        delivery::CorporateCustomer(
            "Ольга", delivery::ContactInfo("+375297654321", "o@c.com"),
            delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(0, 0),
            delivery::AllergenInfo(), "ООО", 15, 0),
        delivery::InvalidDataException);
}

TEST(CorporateCustomerTest, ChargeExpensesRespectsLimit)
{
    std::shared_ptr<delivery::CorporateCustomer> corporate = delivery::testing::makeCorporate();
    corporate->chargeExpenses(delivery::Money::fromKopecks(499999));
    EXPECT_EQ(corporate->spentThisMonthKopecks(), 499999);
    EXPECT_THROW(corporate->chargeExpenses(delivery::Money::fromKopecks(10000)),
                 delivery::InvalidDataException);
    corporate->chargeExpenses(delivery::Money::fromKopecks(1));
    EXPECT_EQ(corporate->spentThisMonthKopecks(), 500000);
}

TEST(CourierTest, StoresFieldsAndValidates)
{
    const std::shared_ptr<delivery::Courier> courier = delivery::testing::makeCourier("Алексей");
    EXPECT_EQ(courier->name(), "Алексей");
    EXPECT_EQ(courier->status(), delivery::CourierStatus::Available);
    EXPECT_EQ(courier->vehicle().type(), delivery::VehicleType::Bicycle);
    EXPECT_EQ(courier->earnings().kopecks(), 0);
    EXPECT_EQ(courier->completedDeliveries(), 0);
    EXPECT_THROW(
        delivery::Courier("", delivery::ContactInfo("+375291112233", "a@b.com"),
                          delivery::Vehicle(delivery::VehicleType::Car, 10.0, ""), 5.0),
        delivery::InvalidDataException);
    EXPECT_THROW(
        delivery::Courier("А", delivery::ContactInfo("+375291112233", "a@b.com"),
                          delivery::Vehicle(delivery::VehicleType::Car, 10.0, ""), 0.0),
        delivery::InvalidDataException);
}

TEST(CourierTest, CanServeChecksCapacityDistanceAndStatus)
{
    std::shared_ptr<delivery::Courier> courier = delivery::testing::makeCourier("Алексей");
    const delivery::GeoPoint pickup(53.90, 27.55);
    const delivery::GeoPoint drop(53.91, 27.56);
    EXPECT_TRUE(courier->canServe(pickup, drop, 10.0));
    EXPECT_FALSE(courier->canServe(pickup, delivery::GeoPoint(55.0, 30.0), 10.0));
    EXPECT_FALSE(courier->canServe(pickup, drop, 20.0));
    courier->setStatus(delivery::CourierStatus::Delivering);
    EXPECT_FALSE(courier->canServe(pickup, drop, 10.0));
    courier->setStatus(delivery::CourierStatus::Offline);
    EXPECT_FALSE(courier->canServe(pickup, drop, 10.0));
    EXPECT_DOUBLE_EQ(courier->maxDistanceKm(), 10.0);
}

TEST(CourierTest, DeliveryCycleAndRating)
{
    std::shared_ptr<delivery::Courier> courier = delivery::testing::makeCourier("Алексей");
    EXPECT_THROW(courier->completeDelivery(delivery::Money::fromRubles(5)),
                 delivery::InvalidDataException);
    courier->assignToDelivery();
    EXPECT_EQ(courier->status(), delivery::CourierStatus::Delivering);
    EXPECT_THROW(courier->assignToDelivery(), delivery::InvalidDataException);
    courier->completeDelivery(delivery::Money::fromRubles(5));
    EXPECT_EQ(courier->status(), delivery::CourierStatus::Available);
    EXPECT_EQ(courier->earnings().kopecks(), 500);
    EXPECT_EQ(courier->completedDeliveries(), 1);
    courier->addRating(5);
    EXPECT_EQ(courier->rating().count(), 1);
    EXPECT_TRUE(*courier == *delivery::testing::makeCourier("Алексей"));
    EXPECT_FALSE(*courier == *delivery::testing::makeCourier("Марина"));
}
