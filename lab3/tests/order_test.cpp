#include <string>

#include <gtest/gtest.h>

#include "error/DishNotFoundException.h"
#include "error/InvalidDataException.h"
#include "error/InvalidPromoException.h"
#include "error/OrderStatusConflictException.h"
#include "helpers.h"
#include "order/Cart.h"
#include "order/Order.h"
#include "order/OrderHistory.h"
#include "order/OrderHistoryEntry.h"
#include "order/OrderItem.h"
#include "order/PromoCode.h"
#include "value/Money.h"

TEST(OrderItemTest, StoresAndValidates)
{
    const delivery::OrderItem item(delivery::testing::makeDish("Паста", 12), 2, "без сыра");
    EXPECT_EQ(item.dish().name(), "Паста");
    EXPECT_EQ(item.quantity(), 2);
    EXPECT_EQ(item.comment(), "без сыра");
    EXPECT_TRUE(item.hasComment());
    EXPECT_EQ(item.subtotal().kopecks(), 2400);
    EXPECT_DOUBLE_EQ(item.totalWeightGrams(), 600.0);
    EXPECT_THROW(delivery::OrderItem(delivery::testing::makeDish("Паста", 12), 0, ""),
                 delivery::InvalidDataException);
    EXPECT_TRUE(item == delivery::OrderItem(delivery::testing::makeDish("Паста", 12), 2, "без сыра"));
    EXPECT_TRUE(item != delivery::OrderItem(delivery::testing::makeDish("Паста", 12), 1, ""));
}

TEST(CartTest, AddMergesSameDish)
{
    delivery::Cart cart;
    EXPECT_TRUE(cart.isEmpty());
    cart.addItem(delivery::testing::makeDish("Паста", 12), 1);
    cart.addItem(delivery::testing::makeDish("Паста", 12), 2);
    ASSERT_EQ(cart.size(), 1);
    EXPECT_EQ(cart.items().front().quantity(), 3);
    EXPECT_EQ(cart.itemsTotal().kopecks(), 3600);
    EXPECT_DOUBLE_EQ(cart.totalWeightGrams(), 900.0);
    EXPECT_THROW(cart.addItem(delivery::testing::makeDish("Паста", 12), 0),
                 delivery::InvalidDataException);
}

TEST(CartTest, RemoveAndSetQuantity)
{
    delivery::Cart cart;
    cart.addItem(delivery::testing::makeDish("Паста", 12), 1);
    cart.setQuantity("Паста", 5);
    EXPECT_EQ(cart.items().front().quantity(), 5);
    EXPECT_THROW(cart.setQuantity("Паста", 0), delivery::InvalidDataException);
    EXPECT_THROW(cart.setQuantity("Суп", 1), delivery::DishNotFoundException);
    cart.removeItem("Паста");
    EXPECT_TRUE(cart.isEmpty());
    EXPECT_THROW(cart.removeItem("Паста"), delivery::DishNotFoundException);
    cart.addItem(delivery::testing::makeDish("Суп", 8), 1);
    EXPECT_NE(cart.findItem("Суп"), nullptr);
    EXPECT_EQ(cart.findItem("Паста"), nullptr);
    cart.clear();
    EXPECT_TRUE(cart.isEmpty());
}

TEST(CartTest, CollectsAllergens)
{
    delivery::Cart cart;
    cart.addItem(delivery::testing::makeDishWithAllergen("Пирог", 9, delivery::Allergen::Nuts), 1);
    cart.addItem(
        delivery::testing::makeDishWithAllergen("Суп", 9, delivery::Allergen::Gluten), 1);
    const delivery::AllergenInfo allergens = cart.collectAllergens();
    EXPECT_EQ(allergens.size(), 2);
    EXPECT_TRUE(allergens.contains(delivery::Allergen::Nuts));
}

TEST(PromoCodeTest, ValidatesAndApplies)
{
    delivery::PromoCode promo("WELCOME", 10, 1500, 2);
    EXPECT_EQ(promo.code(), "WELCOME");
    EXPECT_EQ(promo.discountPercent(), 10);
    EXPECT_EQ(promo.minOrder().kopecks(), 1500);
    EXPECT_EQ(promo.usageLimit(), 2);
    EXPECT_EQ(promo.usedCount(), 0);
    const delivery::Money total = delivery::Money::fromRubles(30);
    EXPECT_NO_THROW(promo.requireApplicableTo(total));
    EXPECT_EQ(promo.discountFor(total).kopecks(), 300);
    promo.markUsed();
    EXPECT_EQ(promo.usedCount(), 1);
    EXPECT_THROW(promo.requireApplicableTo(delivery::Money::fromRubles(10)),
                 delivery::InvalidPromoException);
    promo.markUsed();
    EXPECT_THROW(promo.markUsed(), delivery::InvalidPromoException);
    EXPECT_THROW(promo.requireApplicableTo(total), delivery::InvalidPromoException);
    EXPECT_TRUE(promo == delivery::PromoCode("WELCOME", 5, 0, 1));
}

TEST(PromoCodeTest, RejectsBadInput)
{
    EXPECT_THROW(delivery::PromoCode("", 10, 0, 1), delivery::InvalidDataException);
    EXPECT_THROW(delivery::PromoCode("X", 0, 0, 1), delivery::InvalidDataException);
    EXPECT_THROW(delivery::PromoCode("X", 51, 0, 1), delivery::InvalidDataException);
    EXPECT_THROW(delivery::PromoCode("X", 10, 0, 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::PromoCode("X", 10, -1, 1), delivery::InvalidDataException);
}

TEST(OrderHistoryEntryTest, StoresTransition)
{
    const delivery::OrderHistoryEntry entry(delivery::OrderStatus::New,
                                            delivery::OrderStatus::Confirmed, 700);
    EXPECT_EQ(entry.from(), delivery::OrderStatus::New);
    EXPECT_EQ(entry.to(), delivery::OrderStatus::Confirmed);
    EXPECT_EQ(entry.atMinute(), 700);
    EXPECT_TRUE(entry == delivery::OrderHistoryEntry(delivery::OrderStatus::New,
                                                     delivery::OrderStatus::Confirmed, 700));
    EXPECT_TRUE(entry != delivery::OrderHistoryEntry(delivery::OrderStatus::New,
                                                     delivery::OrderStatus::Cancelled, 700));
}

TEST(OrderHistoryTest, RecordsAndQueries)
{
    delivery::OrderHistory history;
    EXPECT_EQ(history.size(), 0);
    EXPECT_THROW(history.lastEntry(), delivery::InvalidDataException);
    history.record(delivery::OrderStatus::New, delivery::OrderStatus::Confirmed, 700);
    history.record(delivery::OrderStatus::Confirmed, delivery::OrderStatus::Cooking, 710);
    EXPECT_EQ(history.size(), 2);
    EXPECT_EQ(history.lastEntry().to(), delivery::OrderStatus::Cooking);
    EXPECT_NE(history.findTransitionTo(delivery::OrderStatus::Cooking), nullptr);
    EXPECT_EQ(history.findTransitionTo(delivery::OrderStatus::Delivered), nullptr);
    EXPECT_FALSE(history.wasCancelled());
    history.record(delivery::OrderStatus::Cooking, delivery::OrderStatus::Cancelled, 720);
    EXPECT_TRUE(history.wasCancelled());
    EXPECT_EQ(history.entries().size(), 3);
}

namespace
{

std::shared_ptr<delivery::Order> makeOrder()
{
    delivery::Cart cart;
    cart.addItem(delivery::testing::makeDish("Паста", 12), 2);
    return std::make_shared<delivery::Order>(
        "ORD-1", delivery::testing::makeCustomer("Иван"),
        delivery::testing::makeRestaurant("Вкусно"), cart.items(),
        delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(53.9, 27.5),
        delivery::TimeInterval(700, 800), 700);
}

} // namespace

TEST(OrderTest, ValidatesConstruction)
{
    delivery::Cart cart;
    cart.addItem(delivery::testing::makeDish("Паста", 12), 1);
    const std::shared_ptr<delivery::Customer> customer = delivery::testing::makeCustomer("Иван");
    const std::shared_ptr<delivery::Restaurant> restaurant =
        delivery::testing::makeRestaurant("Вкусно");
    EXPECT_THROW(delivery::Order("", customer, restaurant, cart.items(),
                                 delivery::Address("Минск", "а", "1", 0),
                                 delivery::GeoPoint(0, 0), delivery::TimeInterval(700, 800), 700),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Order("ORD-2", customer, restaurant, {},
                                 delivery::Address("Минск", "а", "1", 0),
                                 delivery::GeoPoint(0, 0), delivery::TimeInterval(700, 800), 700),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Order("ORD-2", nullptr, restaurant, cart.items(),
                                 delivery::Address("Минск", "а", "1", 0),
                                 delivery::GeoPoint(0, 0), delivery::TimeInterval(700, 800), 700),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Order("ORD-2", customer, nullptr, cart.items(),
                                 delivery::Address("Минск", "а", "1", 0),
                                 delivery::GeoPoint(0, 0), delivery::TimeInterval(700, 800), 700),
                 delivery::InvalidDataException);
}

TEST(OrderTest, FollowsStateMachine)
{
    const std::shared_ptr<delivery::Order> order = makeOrder();
    EXPECT_EQ(order->status(), delivery::OrderStatus::New);
    EXPECT_EQ(order->number(), "ORD-1");
    EXPECT_EQ(order->customer().name(), "Иван");
    EXPECT_EQ(order->restaurant().name(), "Вкусно");
    EXPECT_EQ(order->items().size(), 1);
    EXPECT_EQ(order->deliveryAddress().city(), "Минск");
    EXPECT_DOUBLE_EQ(order->deliveryPoint().latitude(), 53.9);
    EXPECT_EQ(order->deliveryWindow().startMinutes(), 700);
    EXPECT_EQ(order->placedAtMinute(), 700);
    EXPECT_FALSE(order->hasCourier());

    EXPECT_FALSE(order->isTransitionAllowed(delivery::OrderStatus::Cooking));
    order->changeStatus(delivery::OrderStatus::Confirmed, 710);
    order->changeStatus(delivery::OrderStatus::Cooking, 720);
    order->changeStatus(delivery::OrderStatus::Ready, 730);
    EXPECT_THROW(order->cancel(740), delivery::OrderStatusConflictException);
    EXPECT_THROW(order->changeStatus(delivery::OrderStatus::Delivered, 740),
                 delivery::OrderStatusConflictException);
}

TEST(OrderTest, AssignCourierOnlyFromReady)
{
    const std::shared_ptr<delivery::Order> order = makeOrder();
    const std::shared_ptr<delivery::Courier> courier = delivery::testing::makeCourier("Алексей");
    order->changeStatus(delivery::OrderStatus::Confirmed, 710);
    EXPECT_THROW(order->assignCourier(courier, 720), delivery::OrderStatusConflictException);
    order->changeStatus(delivery::OrderStatus::Cooking, 720);
    order->changeStatus(delivery::OrderStatus::Ready, 730);
    order->assignCourier(courier, 740);
    EXPECT_TRUE(order->hasCourier());
    EXPECT_EQ(order->courierPtr()->name(), "Алексей");
    EXPECT_EQ(order->customerPtr()->name(), "Иван");
    EXPECT_EQ(order->restaurantPtr()->name(), "Вкусно");
    order->changeStatus(delivery::OrderStatus::PickedUp, 750);
    order->changeStatus(delivery::OrderStatus::Delivered, 760);
    EXPECT_FALSE(order->isTransitionAllowed(delivery::OrderStatus::PickedUp));
    EXPECT_EQ(order->history().entries().size(), 7);
}

TEST(OrderTest, TotalsAndDiscount)
{
    const std::shared_ptr<delivery::Order> order = makeOrder();
    EXPECT_EQ(order->itemsTotal().kopecks(), 2400);
    EXPECT_EQ(order->total().kopecks(), 2400);
    order->setDeliveryFee(delivery::Money::fromRubles(4));
    order->applyDiscount(10);
    EXPECT_EQ(order->discountPercent(), 10);
    EXPECT_EQ(order->discountAmount().kopecks(), 240);
    EXPECT_EQ(order->total().kopecks(), 2560);
    EXPECT_THROW(order->applyDiscount(101), delivery::InvalidDataException);
    EXPECT_THROW(order->applyDiscount(-1), delivery::InvalidDataException);
    EXPECT_DOUBLE_EQ(order->totalWeightGrams(), 600.0);
    EXPECT_TRUE(*order == *makeOrder());
    const delivery::Order other("ORD-7", order->customerPtr(), order->restaurantPtr(),
                                order->items(), order->deliveryAddress(), order->deliveryPoint(),
                                order->deliveryWindow(), 700);
    EXPECT_TRUE(*order != other);
}

TEST(OrderTest, CancelFromNewAndConfirmed)
{
    const std::shared_ptr<delivery::Order> order = makeOrder();
    order->cancel(720);
    EXPECT_EQ(order->status(), delivery::OrderStatus::Cancelled);
    const std::shared_ptr<delivery::Order> second = makeOrder();
    second->changeStatus(delivery::OrderStatus::Confirmed, 710);
    second->cancel(720);
    EXPECT_EQ(second->status(), delivery::OrderStatus::Cancelled);
    EXPECT_TRUE(second->history().wasCancelled());
}
