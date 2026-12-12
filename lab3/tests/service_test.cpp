#include <string>

#include <gtest/gtest.h>

#include "error/AllergenConflictException.h"
#include "error/CustomerNotFoundException.h"
#include "error/DishNotFoundException.h"
#include "error/EmptyCartException.h"
#include "error/InvalidDataException.h"
#include "error/InvalidPromoException.h"
#include "error/NoAvailableCourierException.h"
#include "error/OrderNotFoundException.h"
#include "error/OutOfDeliveryZoneException.h"
#include "error/PaymentDeclinedException.h"
#include "error/RestaurantClosedException.h"
#include "error/RestaurantNotFoundException.h"
#include "helpers.h"
#include "order/Order.h"
#include "order/OrderStatus.h"
#include "service/DeliveryService.h"
#include "service/LoyaltyService.h"
#include "service/NotificationService.h"
#include "service/OrderService.h"
#include "service/PaymentService.h"
#include "service/RatingService.h"
#include "service/ReportService.h"
#include "service/SearchService.h"
#include "value/Money.h"

namespace
{

delivery::Cart sampleCart()
{
    delivery::Cart cart;
    cart.addItem(delivery::testing::makeDish("Паста", 12), 2);
    return cart;
}

void cookSampleOrder(const std::shared_ptr<delivery::Order>& order, delivery::testing::TestSystem& system)
{
    system.orders.confirm(order, 710);
    system.orders.startCooking(order, 720);
    system.orders.markReady(order, 730);
}

} // namespace

TEST(OrderServiceTest, PlacesOrderWithFeeAndPromo)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    system.promos.addPromo(delivery::PromoCode("WELCOME", 10, 1500, 2));
    const std::shared_ptr<delivery::Order> order = system.orders.placeOrder(
        "+375291234567", "Вкусно", sampleCart(), delivery::TimeInterval(700, 800), 700, "WELCOME");
    EXPECT_EQ(order->number(), "ORD-1");
    EXPECT_EQ(order->itemsTotal().kopecks(), 2400);
    EXPECT_EQ(order->deliveryFee().kopecks(), 400);
    EXPECT_EQ(order->discountPercent(), 10);
    EXPECT_EQ(order->total().kopecks(), 2560);
    EXPECT_EQ(system.orders.size(), 1);
    EXPECT_EQ(system.orders.orders().front()->number(), "ORD-1");
    EXPECT_EQ(system.orders.findByNumber("ORD-1"), order);
}

TEST(OrderServiceTest, RejectsUnknownCustomerAndRestaurant)
{
    delivery::testing::TestSystem system;
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    EXPECT_THROW(system.orders.placeOrder("+375290000000", "Вкусно", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::CustomerNotFoundException);
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Нет", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::RestaurantNotFoundException);
    EXPECT_EQ(system.orders.size(), 0);
}

TEST(OrderServiceTest, RejectsEmptyCart)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", delivery::Cart(),
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::EmptyCartException);
}

TEST(OrderServiceTest, RejectsClosedRestaurant)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    const std::shared_ptr<delivery::Restaurant> restaurant =
        delivery::testing::makeRestaurant("Вкусно");
    restaurant->pause();
    system.restaurants.registerRestaurant(restaurant);
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::RestaurantClosedException);
}

TEST(OrderServiceTest, RejectsOutOfZoneAddress)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(std::make_shared<delivery::Customer>(
        "Иван", delivery::ContactInfo("+375291234567", "a@b.com"),
        delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(55.0, 30.0),
        delivery::AllergenInfo()));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::OutOfDeliveryZoneException);
}

TEST(OrderServiceTest, RejectsAllergenConflict)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(std::make_shared<delivery::Customer>(
        "Иван", delivery::ContactInfo("+375291234567", "a@b.com"),
        delivery::Address("Минск", "а", "1", 0), delivery::GeoPoint(53.91, 27.56),
        delivery::AllergenInfo({delivery::Allergen::Nuts})));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    delivery::Cart cart;
    cart.addItem(delivery::testing::makeDishWithAllergen("Пирог", 9, delivery::Allergen::Nuts), 1);
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", cart,
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::AllergenConflictException);
}

TEST(OrderServiceTest, RejectsSoldOutDish)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    const std::shared_ptr<delivery::Restaurant> restaurant =
        delivery::testing::makeRestaurant("Вкусно");
    restaurant->menu().findItem("Паста")->markSoldOut();
    system.restaurants.registerRestaurant(restaurant);
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, ""),
                 delivery::DishNotFoundException);
}

TEST(OrderServiceTest, RejectsPromoProblems)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, "NOPE"),
                 delivery::InvalidPromoException);
    system.promos.addPromo(delivery::PromoCode("WELCOME", 10, 5000, 2));
    EXPECT_THROW(system.orders.placeOrder("+375291234567", "Вкусно", sampleCart(),
                                          delivery::TimeInterval(700, 800), 700, "WELCOME"),
                 delivery::InvalidPromoException);
}

TEST(OrderServiceTest, SetsCurrentDayWithValidation)
{
    delivery::testing::TestSystem system;
    EXPECT_NO_THROW(system.orders.setCurrentDay(3));
    EXPECT_THROW(system.orders.setCurrentDay(7), delivery::InvalidDataException);
    EXPECT_THROW(system.orders.setCurrentDay(-1), delivery::InvalidDataException);
}

TEST(OrderServiceTest, FindByNumberThrowsForUnknown)
{
    delivery::testing::TestSystem system;
    EXPECT_THROW(system.orders.findByNumber("ORD-99"), delivery::OrderNotFoundException);
}

TEST(DeliveryServiceTest, AssignsCourierAndDelivers)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    system.couriers.registerCourier(delivery::testing::makeCourier("Алексей"));
    const std::shared_ptr<delivery::Order> order = system.orders.placeOrder(
        "+375291234567", "Вкусно", sampleCart(), delivery::TimeInterval(700, 800), 700, "");
    cookSampleOrder(order, system);
    system.delivery.assignCourier(order, 740);
    EXPECT_EQ(order->status(), delivery::OrderStatus::Assigned);
    EXPECT_TRUE(order->hasCourier());
    system.delivery.pickup(order, 750);
    EXPECT_EQ(order->status(), delivery::OrderStatus::PickedUp);
    system.delivery.deliver(order, 760);
    EXPECT_EQ(order->status(), delivery::OrderStatus::Delivered);
    EXPECT_EQ(order->customerPtr()->completedOrders(), 1);
    EXPECT_EQ(order->courierPtr()->earnings().kopecks(), 300);
    EXPECT_EQ(system.delivery.activeAssignments(), 1);
    EXPECT_EQ(system.delivery.completedDeliveries(), 1);
    EXPECT_EQ(system.delivery.assignmentFor("ORD-1").courierPtr()->name(), "Алексей");
    EXPECT_EQ(system.delivery.routeFor(*order).stopCount(), 2);
    EXPECT_EQ(system.delivery.trackingFor(*order).eventCount(), 3);
}

TEST(DeliveryServiceTest, RejectsNoAvailableCourier)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    const std::shared_ptr<delivery::Order> order = system.orders.placeOrder(
        "+375291234567", "Вкусно", sampleCart(), delivery::TimeInterval(700, 800), 700, "");
    cookSampleOrder(order, system);
    EXPECT_THROW(system.delivery.assignCourier(order, 740),
                 delivery::NoAvailableCourierException);
    EXPECT_THROW(system.delivery.routeFor(*order), delivery::OrderNotFoundException);
    EXPECT_THROW(system.delivery.trackingFor(*order), delivery::OrderNotFoundException);
    EXPECT_THROW(system.delivery.assignmentFor("ORD-1"), delivery::OrderNotFoundException);
}

TEST(DeliveryServiceTest, SkipsBusyAndFarCouriers)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    const std::shared_ptr<delivery::Courier> busy = delivery::testing::makeCourier("Занятой");
    busy->setStatus(delivery::CourierStatus::Delivering);
    system.couriers.registerCourier(busy);
    system.couriers.registerCourier(std::make_shared<delivery::Courier>(
        "Далёкий", delivery::ContactInfo("+375293334455", "a@b.com"),
        delivery::Vehicle(delivery::VehicleType::Bicycle, 1.0, ""), 1.0));
    const std::shared_ptr<delivery::Order> order = system.orders.placeOrder(
        "+375291234567", "Вкусно", sampleCart(), delivery::TimeInterval(700, 800), 700, "");
    cookSampleOrder(order, system);
    EXPECT_THROW(system.delivery.assignCourier(order, 740),
                 delivery::NoAvailableCourierException);
}

TEST(PaymentServiceTest, PaysAndRefunds)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> order = system.placeSampleOrder();
    const std::shared_ptr<delivery::Payment> payment = system.payments.payFor(
        order, delivery::PaymentMethod::CardOnline, 100000);
    EXPECT_EQ(payment->status(), delivery::PaymentStatus::Authorized);
    EXPECT_EQ(system.payments.paymentFor("ORD-1"), payment);
    EXPECT_EQ(system.payments.paymentCount(), 1);
    EXPECT_THROW(system.payments.payFor(order, delivery::PaymentMethod::CardOnline, 100000),
                 delivery::InvalidDataException);
    EXPECT_THROW(system.payments.paymentFor("ORD-2"), delivery::OrderNotFoundException);
}

TEST(PaymentServiceTest, DeclinesOverLimit)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> order = system.placeSampleOrder();
    EXPECT_THROW(system.payments.payFor(order, delivery::PaymentMethod::CardOnline, 100),
                 delivery::PaymentDeclinedException);
}

TEST(PaymentServiceTest, InvoicesAndRefundsOnlyCancelled)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> order = system.placeSampleOrder();
    const delivery::Invoice invoice = system.payments.invoiceFor(*order);
    EXPECT_EQ(invoice.orderNumber(), "ORD-1");
    EXPECT_EQ(invoice.total().kopecks(), order->total().kopecks());
    EXPECT_THROW(system.payments.refundFor(order, "опоздание"), delivery::InvalidDataException);
    system.payments.payFor(order, delivery::PaymentMethod::CardOnline, 100000);
    system.orders.cancel(order, 720);
    const delivery::Refund refund = system.payments.refundFor(order, "опоздание");
    EXPECT_TRUE(refund.isApproved());
}

TEST(RatingServiceTest, RatesOnlyDelivered)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> order = system.placeSampleOrder();
    EXPECT_THROW(system.ratings.rateRestaurant(*order, 5, ""), delivery::InvalidDataException);
    system.orders.confirm(order, 710);
    system.orders.startCooking(order, 720);
    system.orders.markReady(order, 730);
    system.couriers.registerCourier(delivery::testing::makeCourier("Алексей"));
    system.delivery.assignCourier(order, 740);
    system.delivery.pickup(order, 750);
    EXPECT_THROW(system.ratings.rateCourier(*order, 5), delivery::InvalidDataException);
    system.delivery.deliver(order, 760);
    system.ratings.rateRestaurant(*order, 5, "отлично");
    EXPECT_EQ(order->restaurantPtr()->rating().count(), 1);
    system.ratings.rateCourier(*order, 5);
    EXPECT_EQ(order->courierPtr()->rating().count(), 1);
    EXPECT_EQ(system.ratings.processedReviews(), 2);
}

TEST(LoyaltyServiceTest, AwardsPointsForDeliveredOnly)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> order = system.placeSampleOrder();
    EXPECT_THROW(system.loyalty.awardFor(*order), delivery::InvalidDataException);
    system.orders.confirm(order, 710);
    system.orders.startCooking(order, 720);
    system.orders.markReady(order, 730);
    system.couriers.registerCourier(delivery::testing::makeCourier("Алексей"));
    system.delivery.assignCourier(order, 740);
    system.delivery.pickup(order, 750);
    system.delivery.deliver(order, 760);
    const int points = system.loyalty.awardFor(*order);
    EXPECT_EQ(points, order->total().kopecks() / 100);
    EXPECT_EQ(order->customerPtr()->loyaltyPoints(), points);
    EXPECT_EQ(system.loyalty.program().pointsPerRuble(), 1);
}

TEST(SearchServiceTest, SearchesDishesAndRestaurants)
{
    delivery::testing::TestSystem system;
    system.customers.registerCustomer(delivery::testing::makeCustomer("Иван"));
    system.restaurants.registerRestaurant(delivery::testing::makeRestaurant("Вкусно"));
    const std::shared_ptr<delivery::Restaurant> other =
        delivery::testing::makeRestaurant("Другой");
    other->addDish(delivery::testing::makeDish("Паста Карбонара", 14));
    system.restaurants.registerRestaurant(other);
    EXPECT_EQ(system.search.restaurantsDeliveringTo(delivery::GeoPoint(53.91, 27.56)).size(), 2);
    EXPECT_EQ(system.search.findDishesByName("Паста").size(), 3);
    EXPECT_EQ(system.search.findDishesByName("Карбонара").size(), 1);
    EXPECT_EQ(system.search.dishesCheaperThan(*system.restaurants.findByName("Другой"),
                                               delivery::Money::fromRubles(15))
                  .size(),
              3);
    EXPECT_EQ(system.search.vegetarianDishes(*other).size(), 2);
    EXPECT_EQ(system.search
                  .dishesSafeForAllergies(
                      *other, delivery::AllergenInfo({delivery::Allergen::Nuts}))
                  .size(),
              2);
    EXPECT_GT(system.search.queryCount(), 0);
}

TEST(NotificationServiceTest, NotifiesStatuses)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> order = system.placeSampleOrder();
    system.notifications.notifyStatus(*order, 700);
    system.notifications.notify("+375290000000", "акция дня", 710);
    ASSERT_EQ(system.notifications.sentCount(), 2);
    EXPECT_EQ(system.notifications.sent().front().recipientPhone(), "+375291234567");
    EXPECT_NE(system.notifications.sent().front().message().find("ORD-1"), std::string::npos);
    EXPECT_EQ(system.notifications.forRecipient("+375291234567").size(), 1);
    EXPECT_THROW(system.notifications.notify("", "текст", 700), delivery::InvalidDataException);
    EXPECT_THROW(system.notifications.notify("+375290000000", "", 700), delivery::InvalidDataException);
}

TEST(ReportServiceTest, AggregatesOrders)
{
    delivery::testing::TestSystem system;
    const std::shared_ptr<delivery::Order> first = system.placeSampleOrder();
    const std::shared_ptr<delivery::Order> second = system.placeSampleOrder();
    delivery::ReportService emptyReport({});
    EXPECT_THROW(emptyReport.averageOrderTotal(), delivery::InvalidDataException);
    EXPECT_THROW(emptyReport.topRestaurant(), delivery::InvalidDataException);
    system.orders.confirm(first, 710);
    system.orders.startCooking(first, 720);
    system.orders.markReady(first, 730);
    system.couriers.registerCourier(delivery::testing::makeCourier("Алексей"));
    system.delivery.assignCourier(first, 740);
    system.delivery.pickup(first, 750);
    system.delivery.deliver(first, 760);
    system.orders.cancel(second, 720);
    delivery::ReportService report(system.orders.orders());
    EXPECT_EQ(report.orderCount(), 2);
    EXPECT_EQ(report.deliveredCount(), 1);
    EXPECT_EQ(report.cancelledCount(), 1);
    EXPECT_EQ(report.revenue().kopecks(), first->total().kopecks());
    EXPECT_EQ(report.averageOrderTotal().kopecks(), first->total().kopecks());
    EXPECT_EQ(report.topRestaurant(), "Вкусно");
    EXPECT_EQ(report.ordersByRestaurant().at("Вкусно"), 2);
    EXPECT_EQ(report.ordersByStatus().at(delivery::OrderStatus::Delivered), 1);
    EXPECT_EQ(report.ordersByStatus().at(delivery::OrderStatus::Cancelled), 1);
}
