#pragma once

#include <memory>
#include <string>
#include <vector>

#include "order/Cart.h"
#include "order/Order.h"
#include "order/OrderStatus.h"
#include "order/PromoCode.h"
#include "payment/DiscountPolicy.h"
#include "registry/CustomerRegistry.h"
#include "registry/PromoRegistry.h"
#include "registry/RestaurantRegistry.h"
#include "value/TimeInterval.h"

namespace delivery
{

/**
 * @brief Сервис заказов: оформление и конвейер статусов.
 *
 * Проверяет корзину и аллергии, применяет скидки и промокоды,
 * создаёт заказ и ведёт его по конвейеру до готовности.
 */
class OrderService
{
public:
    /**
     * @brief Создаёт сервис.
     * @param customers Реестр клиентов.
     * @param restaurants Реестр ресторанов.
     * @param promos Реестр промокодов.
     * @param discountPolicy Политика скидок.
     */
    OrderService(CustomerRegistry& customers, RestaurantRegistry& restaurants,
                 PromoRegistry& promos, const DiscountPolicy& discountPolicy);

    /**
     * @brief Оформляет заказ из корзины клиента.
     * @param customerPhone Телефон клиента.
     * @param restaurantName Название ресторана.
     * @param cart Корзина; не пустая.
     * @param deliveryWindow Окно доставки.
     * @param atMinute Минута суток оформления.
     * @param promoCode Промокод; пустая строка — без промокода.
     * @throws CustomerNotFoundException Если клиента нет.
     * @throws RestaurantNotFoundException Если ресторана нет.
     * @throws RestaurantClosedException Если ресторан не открыт.
     * @throws OutOfDeliveryZoneException Если адрес вне зон ресторана.
     * @throws AllergenConflictException Если в корзине аллерген клиента.
     * @throws EmptyCartException Если корзина пуста.
     */
    std::shared_ptr<Order> placeOrder(const std::string& customerPhone,
                                      const std::string& restaurantName, const Cart& cart,
                                      const TimeInterval& deliveryWindow, int atMinute,
                                      const std::string& promoCode);

    /**
     * @brief Подтверждает заказ рестораном.
     * @param order Заказ.
     * @param atMinute Минута суток.
     */
    void confirm(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Запускает приготовление заказа.
     * @param order Заказ.
     * @param atMinute Минута суток.
     */
    void startCooking(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Отмечает заказ приготовленным.
     * @param order Заказ.
     * @param atMinute Минута суток.
     */
    void markReady(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Отменяет заказ.
     * @param order Заказ.
     * @param atMinute Минута суток.
     */
    void cancel(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Задаёт текущий день недели для проверок графика.
     * @param dayOfWeek День от 0 (понедельник) до 6.
     * @throws InvalidDataException Если день вне диапазона.
     */
    void setCurrentDay(int dayOfWeek);

    /**
     * @brief Ищет заказ по номеру.
     * @param number Номер заказа.
     * @throws OrderNotFoundException Если заказа нет.
     */
    std::shared_ptr<Order> findByNumber(const std::string& number) const;

    /** @return Все заказы сервиса. */
    const std::vector<std::shared_ptr<Order>>& orders() const;

    /** @return Число заказов. */
    std::size_t size() const;

private:
    void validatePlacement(const Customer& customer, const Restaurant& restaurant,
                           const Cart& cart, int atMinute) const;
    void applyDiscounts(const std::shared_ptr<Order>& order, const std::string& promoCode);

    static void requireValidDay(int dayOfWeek);

    CustomerRegistry& customers_;
    RestaurantRegistry& restaurants_;
    PromoRegistry& promos_;
    const DiscountPolicy& discountPolicy_;
    std::vector<std::shared_ptr<Order>> orders_;
    int nextNumber_;
    int currentDay_;
};

}
