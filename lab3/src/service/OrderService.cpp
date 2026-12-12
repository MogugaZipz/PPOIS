#include "service/OrderService.h"

#include "error/AllergenConflictException.h"
#include "error/CustomerNotFoundException.h"
#include "error/DishNotFoundException.h"
#include "error/EmptyCartException.h"
#include "error/InvalidDataException.h"
#include "error/InvalidPromoException.h"
#include "error/OrderNotFoundException.h"
#include "error/OutOfDeliveryZoneException.h"
#include "error/RestaurantClosedException.h"
#include "error/RestaurantNotFoundException.h"
#include <algorithm>

namespace delivery
{

namespace
{

constexpr int kFirstOrderNumber = 1;
constexpr int kDaysInWeek = 7;

} // namespace

OrderService::OrderService(CustomerRegistry& customers, RestaurantRegistry& restaurants,
                           PromoRegistry& promos, const DiscountPolicy& discountPolicy)
    : customers_(customers),
      restaurants_(restaurants),
      promos_(promos),
      discountPolicy_(discountPolicy),
      orders_(),
      nextNumber_(kFirstOrderNumber),
      currentDay_(0)
{
}

std::shared_ptr<Order> OrderService::placeOrder(const std::string& customerPhone,
                                                const std::string& restaurantName,
                                                const Cart& cart,
                                                const TimeInterval& deliveryWindow, int atMinute,
                                                const std::string& promoCode)
{
    const std::shared_ptr<Customer> customer = customers_.findByPhone(customerPhone);
    if (customer == nullptr)
    {
        throw CustomerNotFoundException("Клиент не зарегистрирован");
    }
    const std::shared_ptr<Restaurant> restaurant = restaurants_.findByName(restaurantName);
    if (restaurant == nullptr)
    {
        throw RestaurantNotFoundException("Ресторан не зарегистрирован");
    }
    validatePlacement(*customer, *restaurant, cart, atMinute);

    auto order = std::make_shared<Order>("ORD-" + std::to_string(nextNumber_), customer,
                                         restaurant, cart.items(), customer->address(),
                                         customer->location(), deliveryWindow, atMinute);
    nextNumber_ += 1;
    order->setDeliveryFee(restaurant->deliveryFeeFor(customer->location()));
    applyDiscounts(order, promoCode);
    orders_.push_back(order);
    return order;
}

void OrderService::confirm(const std::shared_ptr<Order>& order, int atMinute)
{
    order->changeStatus(OrderStatus::Confirmed, atMinute);
}

void OrderService::startCooking(const std::shared_ptr<Order>& order, int atMinute)
{
    order->changeStatus(OrderStatus::Cooking, atMinute);
}

void OrderService::markReady(const std::shared_ptr<Order>& order, int atMinute)
{
    order->changeStatus(OrderStatus::Ready, atMinute);
}

void OrderService::cancel(const std::shared_ptr<Order>& order, int atMinute)
{
    order->cancel(atMinute);
}

void OrderService::setCurrentDay(int dayOfWeek)
{
    requireValidDay(dayOfWeek);
    currentDay_ = dayOfWeek;
}

std::shared_ptr<Order> OrderService::findByNumber(const std::string& number) const
{
    const auto position = std::find_if(orders_.begin(), orders_.end(),
        [&number](const std::shared_ptr<Order>& order) { return order->number() == number; });
    if (position == orders_.end())
    {
        throw OrderNotFoundException("Заказ «" + number + "» не найден");
    }
    return *position;
}

const std::vector<std::shared_ptr<Order>>& OrderService::orders() const
{
    return orders_;
}

std::size_t OrderService::size() const
{
    return orders_.size();
}

void OrderService::validatePlacement(const Customer& customer, const Restaurant& restaurant,
                                     const Cart& cart, int atMinute) const
{
    if (cart.isEmpty())
    {
        throw EmptyCartException("Корзина пуста — заказ не оформить");
    }
    if (!restaurant.isOpenAt(currentDay_, atMinute))
    {
        throw RestaurantClosedException("Ресторан не работает в это время");
    }
    if (!restaurant.deliversTo(customer.location()))
    {
        throw OutOfDeliveryZoneException("Адрес клиента вне зон ресторана");
    }
    if (customer.hasAllergyConflict(cart.collectAllergens()))
    {
        throw AllergenConflictException("В корзине есть аллерген клиента");
    }
    for (const OrderItem& item : cart.items())
    {
        const MenuItem* menuItem = restaurant.menu().findItem(item.dish().name());
        if (menuItem == nullptr || !menuItem->isAvailable())
        {
            throw DishNotFoundException("Блюда «" + item.dish().name() + "» нет в доступе");
        }
    }
}

void OrderService::applyDiscounts(const std::shared_ptr<Order>& order, const std::string& promoCode)
{
    int promoPercent = 0;
    if (!promoCode.empty())
    {
        PromoCode* promo = promos_.findByCode(promoCode);
        if (promo == nullptr)
        {
            throw InvalidPromoException("Промокод не найден");
        }
        promo->requireApplicableTo(order->itemsTotal());
        promoPercent = promo->discountPercent();
        promo->markUsed();
    }
    const int total = discountPolicy_.combine(order->customer().loyaltyDiscountPercent(),
                                              promoPercent);
    if (discountPolicy_.isApplicable(total))
    {
        order->applyDiscount(total);
    }
}

void OrderService::requireValidDay(int dayOfWeek)
{
    if (dayOfWeek < 0 || dayOfWeek >= kDaysInWeek)
    {
        throw InvalidDataException("День недели должен быть от 0 до 6");
    }
}

}
