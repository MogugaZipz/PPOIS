#include "ConsoleMenu.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>

#include "error/DeliveryException.h"
#include "error/OrderNotFoundException.h"
#include "menu/MenuItem.h"
#include "order/PromoCode.h"
#include "people/Courier.h"
#include "people/CorporateCustomer.h"
#include "people/Customer.h"
#include "restaurants/Restaurant.h"
#include "service/ReportService.h"
#include "value/Address.h"

namespace delivery
{

namespace
{

WorkingHours wholeWeek()
{
    WorkingHours hours;
    for (int day = 0; day < 7; ++day)
    {
        hours.setDay(day, TimeInterval(600, 1320));
    }
    return hours;
}

std::string firstWord(const std::string& line)
{
    std::istringstream parser(line);
    std::string command;
    parser >> command;
    return command;
}

std::string restAfterFirst(const std::string& line)
{
    std::istringstream parser(line);
    std::string command;
    std::string rest;
    parser >> command;
    std::getline(parser, rest);
    if (!rest.empty() && rest.front() == ' ')
    {
        rest.erase(0, 1);
    }
    return rest;
}

Dish makeDemoDish(const std::string& name, DishCategory category, int rubles, double weight,
                  bool vegetarian, int spicy)
{
    return Dish(name, category, Money::fromRubles(rubles), weight,
                NutritionalValue(150.0, 8.0, 5.0, 20.0), AllergenInfo(), spicy, vegetarian);
}

std::string describeStatus(OrderStatus status)
{
    switch (status)
    {
    case OrderStatus::New:
        return "новый";
    case OrderStatus::Confirmed:
        return "подтверждён";
    case OrderStatus::Cooking:
        return "готовится";
    case OrderStatus::Ready:
        return "приготовлен";
    case OrderStatus::Assigned:
        return "у курьера";
    case OrderStatus::PickedUp:
        return "в пути";
    case OrderStatus::Delivered:
        return "доставлен";
    case OrderStatus::Cancelled:
        return "отменён";
    }
    return "неизвестен";
}

} // namespace

ConsoleMenu::ConsoleMenu(std::istream& in, std::ostream& out)
    : in_(in),
      out_(out),
      customers_(),
      restaurants_(),
      couriers_(),
      promos_(),
      discountPolicy_(30),
      loyaltyProgram_(1, 10),
      orderService_(customers_, restaurants_, promos_, discountPolicy_),
      deliveryService_(couriers_, 5, Money::fromRubles(3)),
      paymentService_(),
      ratingService_(),
      loyaltyService_(loyaltyProgram_),
      searchService_(restaurants_),
      notifications_(),
      cart_(),
      clockMinute_(720),
      currentDay_(0)
{
    loadDemoData();
}

void ConsoleMenu::run()
{
    showHelp();
    std::string line;
    while (true)
    {
        out_ << "> ";
        if (!std::getline(in_, line))
        {
            break;
        }
        if (line == "exit")
        {
            break;
        }
        if (!line.empty())
        {
            try
            {
                handleCommand(line);
            }
            catch (const DeliveryException& error)
            {
                out_ << "Ошибка: " << error.what() << '\n';
            }
        }
    }
}

void ConsoleMenu::handleCommand(const std::string& line)
{
    const std::string command = firstWord(line);
    const std::string argument = restAfterFirst(line);
    if (command == "help")
    {
        showHelp();
    }
    else if (command == "customers")
    {
        doListCustomers();
    }
    else if (command == "restaurants")
    {
        doListRestaurants();
    }
    else if (command == "menu")
    {
        doShowMenu(argument);
    }
    else if (command == "add-dish")
    {
        doAddDish(argument);
    }
    else if (command == "soldout")
    {
        doMarkSoldOut(argument);
    }
    else if (command == "couriers")
    {
        doListCouriers();
    }
    else if (command == "cart-add")
    {
        doCartAdd(argument);
    }
    else if (command == "cart-remove")
    {
        doCartRemove(argument);
    }
    else if (command == "cart")
    {
        doCartShow();
    }
    else if (command == "order")
    {
        doPlaceOrder(argument);
    }
    else if (command == "confirm")
    {
        doAdvance(argument, OrderStatus::Confirmed);
    }
    else if (command == "cook")
    {
        doAdvance(argument, OrderStatus::Cooking);
    }
    else if (command == "ready")
    {
        doAdvance(argument, OrderStatus::Ready);
    }
    else if (command == "cancel")
    {
        doAdvance(argument, OrderStatus::Cancelled);
    }
    else if (command == "assign")
    {
        doAssignCourier(argument);
    }
    else if (command == "pickup")
    {
        doDeliver(argument);
    }
    else if (command == "deliver")
    {
        doDeliver(argument);
    }
    else if (command == "pay")
    {
        doPay(argument);
    }
    else if (command == "invoice")
    {
        doInvoice(argument);
    }
    else if (command == "status")
    {
        doStatus(argument);
    }
    else if (command == "track")
    {
        doTrack(argument);
    }
    else if (command == "rate")
    {
        doRate(argument);
    }
    else if (command == "search-dish")
    {
        doSearchDish(argument);
    }
    else if (command == "report")
    {
        doReport();
    }
    else if (command == "notifications")
    {
        doNotifications();
    }
    else if (command == "loyalty")
    {
        doLoyalty(argument);
    }
    else if (command == "clock")
    {
        doSetClock(argument);
    }
    else if (command == "day")
    {
        doSetDay(argument);
    }
    else
    {
        out_ << "Неизвестная команда, введите help\n";
    }
}

void ConsoleMenu::showHelp()
{
    out_ << "Команды сервиса доставки еды:\n"
         << "  customers                        — клиенты\n"
         << "  restaurants                      — рестораны\n"
         << "  menu <ресторан>                  — меню ресторана\n"
         << "  add-dish <ресторан> <блюдо> <руб> — добавить блюдо\n"
         << "  soldout <ресторан> <блюдо>       — блюдо закончилось\n"
         << "  couriers                         — курьеры\n"
         << "  cart-add <блюдо> <кол-во>        — добавить в корзину\n"
         << "  cart-remove <блюдо>              — убрать из корзины\n"
         << "  cart                             — показать корзину\n"
         << "  order <телефон> <ресторан> [промокод] — оформить заказ\n"
         << "  confirm|cook|ready|cancel <номер> — конвейер статусов\n"
         << "  assign <номер>                   — назначить курьера\n"
         << "  pickup <номер>                   — курьер забрал\n"
         << "  deliver <номер>                  — доставить\n"
         << "  pay <номер> <card|cash|online>   — оплатить\n"
         << "  invoice <номер>                  — счёт\n"
         << "  status <номер>                   — статус и история\n"
         << "  track <номер>                    — отслеживание\n"
         << "  rate <номер> <1-5>               — оценить заказ\n"
         << "  search-dish <часть названия>     — поиск блюда\n"
         << "  report                           — отчёты\n"
         << "  notifications                    — уведомления\n"
         << "  loyalty <номер>                  — начислить баллы\n"
         << "  clock <минута>                   — текущее время (720 = 12:00)\n"
         << "  day <0-6>                        — текущий день недели\n"
         << "  help                             — этот список\n"
         << "  exit                             — выход\n";
}

void ConsoleMenu::loadDemoData()
{
    auto pizza = std::make_shared<Restaurant>(
        "PizzaMafia", Address("Минск", "Притыцкого", "29", 5), GeoPoint(53.9, 27.5),
        wholeWeek());
    pizza->open();
    pizza->addDish(makeDemoDish("Пепперони", DishCategory::Main, 18, 450, false, 1));
    pizza->addDish(makeDemoDish("Маргарита", DishCategory::Main, 14, 400, true, 0));
    pizza->addDish(makeDemoDish("Салат Цезарь", DishCategory::Salad, 9, 200, false, 0));
    pizza->addDish(makeDemoDish("Тирамису", DishCategory::Dessert, 7, 120, true, 0));
    pizza->addZone(DeliveryZone("центр", GeoPoint(53.9, 27.55), 6.0, Money::fromRubles(4)));
    pizza->addZone(DeliveryZone("окраины", GeoPoint(53.9, 27.5), 12.0, Money::fromRubles(6)));
    restaurants_.registerRestaurant(pizza);

    auto sushi = std::make_shared<Restaurant>(
        "SushiWok", Address("Минск", "Кальварийская", "1", 0), GeoPoint(53.91, 27.55),
        wholeWeek());
    sushi->open();
    sushi->addDish(makeDemoDish("Филадельфия", DishCategory::Main, 22, 300, false, 0));
    sushi->addDish(makeDemoDish("Мисо-суп", DishCategory::Soup, 6, 250, true, 0));
    sushi->addZone(DeliveryZone("город", GeoPoint(53.9, 27.55), 15.0, Money::fromRubles(5)));
    restaurants_.registerRestaurant(sushi);

    auto regular = std::make_shared<Customer>(
        "Иван", ContactInfo("+375291234567", "ivan@example.com"),
        Address("Минск", "Кунцевщина", "12", 34), GeoPoint(53.905, 27.47), AllergenInfo());
    customers_.registerCustomer(regular);

    auto corporate = std::make_shared<CorporateCustomer>(
        "Ольга", ContactInfo("+375297654321", "olga@corp.com"),
        Address("Минск", "Притыцкого", "70", 1), GeoPoint(53.908, 27.52), AllergenInfo(),
        "ООО Ромашка", 15, 500000);
    customers_.registerCustomer(corporate);

    couriers_.registerCourier(std::make_shared<Courier>(
        "Алексей", ContactInfo("+375291112233", "alex@example.com"),
        Vehicle(VehicleType::Bicycle, 15.0, ""), 7.0));
    couriers_.registerCourier(std::make_shared<Courier>(
        "Марина", ContactInfo("+375294445566", "marina@example.com"),
        Vehicle(VehicleType::Car, 40.0, "А123ВС-1"), 20.0));
    for (const std::shared_ptr<Courier>& courier : couriers_.couriers())
    {
        courier->setStatus(CourierStatus::Available);
    }

    promos_.addPromo(PromoCode("WELCOME", 10, 1500, 100));

    orderService_.setCurrentDay(currentDay_);
    out_ << "Демо-данные загружены: 2 ресторана, 2 клиента, 2 курьера, промокод WELCOME\n";
}

void ConsoleMenu::doListCustomers()
{
    for (const std::shared_ptr<Customer>& customer : customers_.customers())
    {
        out_ << customer->name() << ' ' << customer->contact().phone() << " (заказов: "
             << customer->completedOrders() << ", баллы: " << customer->loyaltyPoints() << ")\n";
    }
}

void ConsoleMenu::doListRestaurants()
{
    for (const std::shared_ptr<Restaurant>& restaurant : restaurants_.restaurants())
    {
        out_ << restaurant->name() << " — блюд: " << restaurant->menu().size()
             << ", зон: " << restaurant->zones().size() << '\n';
    }
}

void ConsoleMenu::doShowMenu(const std::string& argument)
{
    const std::shared_ptr<Restaurant> restaurant = restaurants_.findByName(argument);
    if (restaurant == nullptr)
    {
        out_ << "Ресторан не найден\n";
        return;
    }
    for (const MenuItem& item : restaurant->menu().items())
    {
        out_ << (item.isAvailable() ? "[+] " : "[-] ") << item.dish().name() << " — "
             << item.price() << '\n';
    }
}

void ConsoleMenu::doAddDish(const std::string& argument)
{
    std::istringstream parser(argument);
    std::string restaurantName;
    std::string dishName;
    int rubles = 0;
    if (!(parser >> restaurantName >> dishName >> rubles))
    {
        out_ << "Использование: add-dish <ресторан> <блюдо> <руб>\n";
        return;
    }
    const std::shared_ptr<Restaurant> restaurant = restaurants_.findByName(restaurantName);
    if (restaurant == nullptr)
    {
        out_ << "Ресторан не найден\n";
        return;
    }
    restaurant->addDish(makeDemoDish(dishName, DishCategory::Main, rubles, 350, false, 0));
    out_ << "Блюдо добавлено\n";
}

void ConsoleMenu::doMarkSoldOut(const std::string& argument)
{
    std::istringstream parser(argument);
    std::string restaurantName;
    std::string dishName;
    if (!(parser >> restaurantName >> dishName))
    {
        out_ << "Использование: soldout <ресторан> <блюдо>\n";
        return;
    }
    const std::shared_ptr<Restaurant> restaurant = restaurants_.findByName(restaurantName);
    if (restaurant == nullptr)
    {
        out_ << "Ресторан не найден\n";
        return;
    }
    MenuItem* item = restaurant->menu().findItem(dishName); // hmm: const method?
    if (item == nullptr)
    {
        out_ << "Блюда нет в меню\n";
        return;
    }
    item->markSoldOut();
    out_ << "Блюдо помечено закончившимся\n";
}

void ConsoleMenu::doListCouriers()
{
    for (const std::shared_ptr<Courier>& courier : couriers_.couriers())
    {
        out_ << courier->name() << " — заработок: " << courier->earnings() << ", доставок: "
             << courier->completedDeliveries() << '\n';
    }
}

void ConsoleMenu::doCartAdd(const std::string& argument)
{
    std::istringstream parser(argument);
    std::string dishName;
    int quantity = 1;
    parser >> dishName >> quantity;
    if (dishName.empty())
    {
        out_ << "Использование: cart-add <блюдо> <кол-во>\n";
        return;
    }
    for (const std::shared_ptr<Restaurant>& restaurant : restaurants_.restaurants())
    {
        const MenuItem* item = restaurant->menu().findItem(dishName);
        if (item != nullptr)
        {
            cart_.addItem(item->dish(), quantity);
            out_ << "Добавлено в корзину: " << dishName << '\n';
            return;
        }
    }
    out_ << "Блюдо не найдено ни в одном ресторане\n";
}

void ConsoleMenu::doCartRemove(const std::string& argument)
{
    cart_.removeItem(argument);
    out_ << "Убрано из корзины: " << argument << '\n';
}

void ConsoleMenu::doCartShow()
{
    if (cart_.isEmpty())
    {
        out_ << "Корзина пуста\n";
        return;
    }
    for (const OrderItem& item : cart_.items())
    {
        out_ << item.dish().name() << " x" << item.quantity() << " — " << item.subtotal() << '\n';
    }
    out_ << "Итого: " << cart_.itemsTotal() << '\n';
}

void ConsoleMenu::doPlaceOrder(const std::string& argument)
{
    std::istringstream parser(argument);
    std::string phone;
    std::string restaurantName;
    std::string promo;
    if (!(parser >> phone >> restaurantName))
    {
        out_ << "Использование: order <телефон> <ресторан> [промокод]\n";
        return;
    }
    parser >> promo;
    const std::shared_ptr<Order> order = orderService_.placeOrder(
        phone, restaurantName, cart_, TimeInterval(clockMinute_ - 30, clockMinute_ + 90),
        clockMinute_, promo);
    cart_.clear();
    out_ << "Заказ " << order->number() << " оформлен, итого: " << order->total() << '\n';
    notifyStatus(order);
}

void ConsoleMenu::doAdvance(const std::string& argument, OrderStatus target)
{
    const std::shared_ptr<Order> order = requireOrder(argument);
    switch (target)
    {
    case OrderStatus::Confirmed:
        orderService_.confirm(order, clockMinute_);
        break;
    case OrderStatus::Cooking:
        orderService_.startCooking(order, clockMinute_);
        break;
    case OrderStatus::Ready:
        orderService_.markReady(order, clockMinute_);
        break;
    case OrderStatus::Cancelled:
        orderService_.cancel(order, clockMinute_);
        break;
    default:
        break;
    }
    out_ << "Заказ " << order->number() << ": " << describeStatus(order->status()) << '\n';
    notifyStatus(order);
}

void ConsoleMenu::doAssignCourier(const std::string& argument)
{
    const std::shared_ptr<Order> order = requireOrder(argument);
    deliveryService_.assignCourier(order, clockMinute_);
    out_ << "Курьер " << order->courierPtr()->name() << " назначен на " << order->number() << '\n';
    notifyStatus(order);
}

void ConsoleMenu::doDeliver(const std::string& argument)
{
    const std::string number = argument;
    const std::shared_ptr<Order> order = requireOrder(number);
    if (order->status() == OrderStatus::Assigned)
    {
        deliveryService_.pickup(order, clockMinute_);
        out_ << "Заказ " << order->number() << ": в пути\n";
    }
    else
    {
        deliveryService_.deliver(order, clockMinute_);
        out_ << "Заказ " << order->number() << ": доставлен\n";
    }
    notifyStatus(order);
}

void ConsoleMenu::doPay(const std::string& argument)
{
    std::istringstream parser(argument);
    std::string number;
    std::string method;
    if (!(parser >> number >> method))
    {
        out_ << "Использование: pay <номер> <card|cash|online>\n";
        return;
    }
    const std::shared_ptr<Order> order = requireOrder(number);
    PaymentMethod paymentMethod = PaymentMethod::CardOnline;
    if (method == "cash")
    {
        paymentMethod = PaymentMethod::CashOnDelivery;
    }
    else if (method == "online")
    {
        paymentMethod = PaymentMethod::CardOnline;
    }
    else
    {
        paymentMethod = PaymentMethod::CardOnDelivery;
    }
    const std::shared_ptr<Payment> payment = paymentService_.payFor(order, paymentMethod, 10000000);
    out_ << "Оплата " << payment->amount() << " принята\n";
}

void ConsoleMenu::doInvoice(const std::string& argument)
{
    const std::shared_ptr<Order> order = requireOrder(argument);
    const Invoice invoice = paymentService_.invoiceFor(*order);
    out_ << "Счёт " << invoice.orderNumber() << ": позиции " << invoice.itemsSubtotal()
         << ", скидка " << invoice.discount() << ", доставка " << invoice.deliveryFee()
         << ", итого " << invoice.total() << '\n';
}

void ConsoleMenu::doStatus(const std::string& argument)
{
    const std::shared_ptr<Order> order = requireOrder(argument);
    out_ << "Заказ " << order->number() << " — " << describeStatus(order->status()) << '\n';
    for (const OrderHistoryEntry& entry : order->history().entries())
    {
        out_ << "  " << describeStatus(entry.from()) << " -> " << describeStatus(entry.to())
             << " в " << entry.atMinute() / 60 << ":" << std::setw(2) << std::setfill('0')
             << entry.atMinute() % 60 << '\n';
    }
}

void ConsoleMenu::doTrack(const std::string& argument)
{
    const std::shared_ptr<Order> order = requireOrder(argument);
    try
    {
        const DeliveryTracking& tracking = deliveryService_.trackingFor(*order);
        for (const DeliveryTracking::Event& event : tracking.events())
        {
            out_ << "  [" << event.atMinute << "] " << event.description << '\n';
        }
    }
    catch (const OrderNotFoundException&)
    {
        out_ << "Заказ ещё не передавался курьеру\n";
    }
}

void ConsoleMenu::doRate(const std::string& argument)
{
    std::istringstream parser(argument);
    std::string number;
    int stars = 0;
    if (!(parser >> number >> stars))
    {
        out_ << "Использование: rate <номер> <1-5>\n";
        return;
    }
    const std::shared_ptr<Order> order = requireOrder(number);
    ratingService_.rateRestaurant(*order, stars, std::string());
    ratingService_.rateCourier(*order, stars);
    out_ << "Спасибо за оценку\n";
}

void ConsoleMenu::doSearchDish(const std::string& argument)
{
    for (const auto& entry : searchService_.findDishesByName(argument))
    {
        out_ << entry.first->name() << " — " << entry.second->name() << " (" << entry.second->price()
             << ")\n";
    }
}

void ConsoleMenu::doReport()
{
    ReportService report(orderService_.orders());
    out_ << "Заказов: " << report.orderCount() << ", доставлено: " << report.deliveredCount()
         << ", отменено: " << report.cancelledCount() << '\n';
    if (report.deliveredCount() > 0)
    {
        out_ << "Выручка: " << report.revenue() << ", средний чек: " << report.averageOrderTotal()
             << '\n';
    }
}

void ConsoleMenu::doNotifications()
{
    for (const Notification& notification : notifications_.sent())
    {
        out_ << "  [" << notification.atMinute() << "] " << notification.recipientPhone() << ": "
             << notification.message() << '\n';
    }
}

void ConsoleMenu::doLoyalty(const std::string& argument)
{
    const std::shared_ptr<Order> order = requireOrder(argument);
    const int points = loyaltyService_.awardFor(*order);
    out_ << "Начислено баллов: " << points << '\n';
}

void ConsoleMenu::doSetClock(const std::string& argument)
{
    std::istringstream parser(argument);
    int minute = 0;
    if (!(parser >> minute))
    {
        out_ << "Использование: clock <минута>\n";
        return;
    }
    clockMinute_ = minute;
    out_ << "Текущее время: " << minute / 60 << ":" << std::setw(2) << std::setfill('0')
         << minute % 60 << '\n';
}

void ConsoleMenu::doSetDay(const std::string& argument)
{
    std::istringstream parser(argument);
    int day = 0;
    if (!(parser >> day))
    {
        out_ << "Использование: day <0-6>\n";
        return;
    }
    orderService_.setCurrentDay(day);
    currentDay_ = day;
    out_ << "Текущий день недели: " << day << '\n';
}

std::shared_ptr<Order> ConsoleMenu::requireOrder(const std::string& number)
{
    return orderService_.findByNumber(number);
}

void ConsoleMenu::notifyStatus(const std::shared_ptr<Order>& order)
{
    notifications_.notifyStatus(*order, clockMinute_);
}

}
