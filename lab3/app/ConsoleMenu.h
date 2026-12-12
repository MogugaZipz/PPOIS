#pragma once

#include <iosfwd>
#include <string>

#include "order/Cart.h"
#include "order/Order.h"
#include "payment/DiscountPolicy.h"
#include "payment/LoyaltyProgram.h"
#include "registry/CourierRegistry.h"
#include "registry/CustomerRegistry.h"
#include "registry/PromoRegistry.h"
#include "registry/RestaurantRegistry.h"
#include "service/DeliveryService.h"
#include "service/LoyaltyService.h"
#include "service/NotificationService.h"
#include "service/OrderService.h"
#include "service/PaymentService.h"
#include "service/RatingService.h"
#include "service/SearchService.h"

namespace delivery
{

/**
 * @brief Консольный интерфейс сервиса доставки еды.
 *
 * Только ввод-вывод: вся логика остаётся в сервисах и доменных
 * классах. При запуске система наполнена демо-данными: рестораны,
 * клиенты, курьеры и промокод.
 */
class ConsoleMenu
{
public:
    ConsoleMenu(std::istream& in, std::ostream& out);

    /** @brief Главный цикл: читает команды до «exit». */
    void run();

private:
    void handleCommand(const std::string& line);
    void showHelp();
    void loadDemoData();

    void doListCustomers();
    void doListRestaurants();
    void doShowMenu(const std::string& argument);
    void doAddDish(const std::string& argument);
    void doMarkSoldOut(const std::string& argument);
    void doListCouriers();
    void doCartAdd(const std::string& argument);
    void doCartRemove(const std::string& argument);
    void doCartShow();
    void doPlaceOrder(const std::string& argument);
    void doAdvance(const std::string& argument, OrderStatus target);
    void doAssignCourier(const std::string& argument);
    void doDeliver(const std::string& argument);
    void doPay(const std::string& argument);
    void doInvoice(const std::string& argument);
    void doStatus(const std::string& argument);
    void doTrack(const std::string& argument);
    void doRate(const std::string& argument);
    void doSearchDish(const std::string& argument);
    void doReport();
    void doNotifications();
    void doLoyalty(const std::string& argument);
    void doSetClock(const std::string& argument);
    void doSetDay(const std::string& argument);

    std::shared_ptr<Order> requireOrder(const std::string& number);
    void notifyStatus(const std::shared_ptr<Order>& order);

    std::istream& in_;
    std::ostream& out_;
    CustomerRegistry customers_;
    RestaurantRegistry restaurants_;
    CourierRegistry couriers_;
    PromoRegistry promos_;
    DiscountPolicy discountPolicy_;
    LoyaltyProgram loyaltyProgram_;
    OrderService orderService_;
    DeliveryService deliveryService_;
    PaymentService paymentService_;
    RatingService ratingService_;
    LoyaltyService loyaltyService_;
    SearchService searchService_;
    NotificationService notifications_;
    Cart cart_;
    int clockMinute_;
    int currentDay_;
};

}
