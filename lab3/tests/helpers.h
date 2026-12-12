#pragma once

#include <memory>
#include <string>

#include "menu/AllergenInfo.h"
#include "menu/Dish.h"
#include "order/Cart.h"
#include "order/PromoCode.h"
#include "people/CorporateCustomer.h"
#include "people/Courier.h"
#include "people/Customer.h"
#include "restaurants/Restaurant.h"
#include "service/DeliveryService.h"
#include "service/LoyaltyService.h"
#include "service/NotificationService.h"
#include "service/OrderService.h"
#include "service/PaymentService.h"
#include "service/RatingService.h"
#include "service/SearchService.h"
#include "value/Address.h"
#include "value/ContactInfo.h"
#include "value/GeoPoint.h"
#include "value/Money.h"
#include "value/TimeInterval.h"
#include "value/WorkingHours.h"

namespace delivery
{
namespace testing
{

inline Dish makeDish(const std::string& name, int rubles, bool vegetarian = true)
{
    return Dish(name, DishCategory::Main, Money::fromRubles(rubles), 300.0,
                NutritionalValue(150.0, 8.0, 5.0, 20.0), AllergenInfo(), 0, vegetarian);
}

inline Dish makeDishWithAllergen(const std::string& name, int rubles, Allergen allergen)
{
    return Dish(name, DishCategory::Main, Money::fromRubles(rubles), 300.0,
                NutritionalValue(150.0, 8.0, 5.0, 20.0), AllergenInfo({allergen}), 0, false);
}

inline WorkingHours wholeWeek()
{
    WorkingHours hours;
    for (int day = 0; day < 7; ++day)
    {
        hours.setDay(day, TimeInterval(600, 1320));
    }
    return hours;
}

inline std::shared_ptr<Restaurant> makeRestaurant(const std::string& name)
{
    auto restaurant = std::make_shared<Restaurant>(
        name, Address("Минск", "Центральная", "1", 2), GeoPoint(53.90, 27.55), wholeWeek());
    restaurant->open();
    restaurant->addDish(makeDish("Паста", 12));
    restaurant->addDish(makeDishWithAllergen("Пирог с орехами", 9, Allergen::Nuts));
    restaurant->addZone(DeliveryZone("город", GeoPoint(53.90, 27.55), 10.0, Money::fromRubles(4)));
    return restaurant;
}

inline std::shared_ptr<Customer> makeCustomer(const std::string& name)
{
    return std::make_shared<Customer>(
        name, ContactInfo("+375291234567", "user@example.com"),
        Address("Минск", "Загородная", "5", 10), GeoPoint(53.91, 27.56), AllergenInfo());
}

inline std::shared_ptr<CorporateCustomer> makeCorporate()
{
    return std::make_shared<CorporateCustomer>(
        "Ольга", ContactInfo("+375297654321", "olga@corp.com"),
        Address("Минск", "Притыцкого", "70", 1), GeoPoint(53.91, 27.56), AllergenInfo(),
        "ООО Ромашка", 15, 500000);
}

inline std::shared_ptr<Courier> makeCourier(const std::string& name)
{
    auto courier = std::make_shared<Courier>(
        name, ContactInfo("+375295556677", "courier@example.com"),
        Vehicle(VehicleType::Bicycle, 15.0, ""), 10.0);
    courier->setStatus(CourierStatus::Available);
    return courier;
}

struct TestSystem
{
    CustomerRegistry customers;
    RestaurantRegistry restaurants;
    CourierRegistry couriers;
    PromoRegistry promos;
    DiscountPolicy policy{30};
    LoyaltyProgram program{1, 10};
    OrderService orders;
    DeliveryService delivery;
    PaymentService payments;
    RatingService ratings;
    LoyaltyService loyalty;
    SearchService search;
    NotificationService notifications;

    TestSystem()
        : orders(customers, restaurants, promos, policy),
          delivery(couriers, 5, Money::fromRubles(3)),
          payments(),
          ratings(),
          loyalty(program),
          search(restaurants),
          notifications()
    {
        orders.setCurrentDay(0);
    }

    std::shared_ptr<Order> placeSampleOrder()
    {
        if (customers.findByPhone("+375291234567") == nullptr)
        {
            customers.registerCustomer(makeCustomer("Иван"));
        }
        if (restaurants.findByName("Вкусно") == nullptr)
        {
            restaurants.registerRestaurant(makeRestaurant("Вкусно"));
        }
        Cart cart;
        cart.addItem(makeDish("Паста", 12), 2);
        return orders.placeOrder("+375291234567", "Вкусно", cart, TimeInterval(700, 800), 700,
                                 std::string());
    }
};

} // namespace testing
} // namespace delivery
