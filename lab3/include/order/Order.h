#pragma once

#include <memory>
#include <string>
#include <vector>

#include "order/OrderHistory.h"
#include "order/OrderItem.h"
#include "order/OrderStatus.h"
#include "people/Courier.h"
#include "people/Customer.h"
#include "restaurants/Restaurant.h"
#include "value/Address.h"
#include "value/GeoPoint.h"
#include "value/Money.h"
#include "value/TimeInterval.h"

namespace delivery
{

/**
 * @brief Заказ доставки: конвейер статусов и состав.
 *
 * Машина состояний: New → Confirmed → Cooking → Ready → Assigned →
 * PickedUp → Delivered. Отменить можно только до начала готовки.
 * Хранит умные указатели на клиента (полиморфная скидка),
 * ресторан и курьера.
 */
class Order
{
public:
    /**
     * @brief Создаёт заказ из корзины.
     * @param number Номер заказа; не пустой.
     * @param customer Клиент.
     * @param restaurant Ресторан.
     * @param items Позиции заказа; не пустой список.
     * @param deliveryAddress Адрес доставки.
     * @param deliveryPoint Координаты доставки.
     * @param deliveryWindow Окно доставки.
     * @param placedAtMinute Минута суток оформления.
     * @throws InvalidDataException Если номер пуст или нет позиций.
     */
    Order(std::string number, std::shared_ptr<Customer> customer,
          std::shared_ptr<Restaurant> restaurant, std::vector<OrderItem> items,
          Address deliveryAddress, GeoPoint deliveryPoint, TimeInterval deliveryWindow,
          int placedAtMinute);

    /** @return Номер заказа. */
    const std::string& number() const;

    /** @return Клиент заказа. */
    const Customer& customer() const;

    /** @return Умный указатель на клиента. */
    const std::shared_ptr<Customer>& customerPtr() const;

    /** @return Ресторан заказа. */
    const Restaurant& restaurant() const;

    /** @return Умный указатель на ресторан. */
    const std::shared_ptr<Restaurant>& restaurantPtr() const;

    /** @return Позиции заказа. */
    const std::vector<OrderItem>& items() const;

    /** @return Адрес доставки. */
    const Address& deliveryAddress() const;

    /** @return Координаты доставки. */
    const GeoPoint& deliveryPoint() const;

    /** @return Окно доставки. */
    const TimeInterval& deliveryWindow() const;

    /** @return Минута суток оформления. */
    int placedAtMinute() const;

    /** @return Текущий статус. */
    OrderStatus status() const;

    /** @return Журнал переходов статуса. */
    const OrderHistory& history() const;

    /**
     * @brief Проверяет допустимость перехода статуса.
     * @param target Целевой статус.
     */
    bool isTransitionAllowed(OrderStatus target) const;

    /**
     * @brief Переводит заказ в новый статус с записью в журнал.
     * @param target Целевой статус.
     * @param atMinute Минута суток перехода.
     * @throws OrderStatusConflictException Если переход недопустим.
     */
    void changeStatus(OrderStatus target, int atMinute);

    /**
     * @brief Отменяет заказ.
     * @param atMinute Минута суток отмены.
     * @throws OrderStatusConflictException Если готовка началась.
     */
    void cancel(int atMinute);

    /**
     * @brief Назначает курьера заказу.
     *
     * Допустимо только из статуса Ready.
     * @param courier Курьер.
     * @param atMinute Минута суток назначения.
     * @throws OrderStatusConflictException Если статус не Ready.
     */
    void assignCourier(std::shared_ptr<Courier> courier, int atMinute);

    /** @return Курьер заказа или nullptr. */
    const std::shared_ptr<Courier>& courierPtr() const;

    /** @return true, если курьер назначен. */
    bool hasCourier() const;

    /**
     * @brief Плата за доставку заказа.
     * @param fee Плата.
     */
    void setDeliveryFee(Money fee);

    /** @return Плата за доставку. */
    const Money& deliveryFee() const;

    /**
     * @brief Применяет промокод и процент скидки клиента.
     * @param discountPercent Итоговый процент скидки от 0 до 100.
     * @throws InvalidDataException Если процент вне диапазона.
     */
    void applyDiscount(int discountPercent);

    /** @return Процент скидки заказа. */
    int discountPercent() const;

    /** @return Сумма позиций. */
    Money itemsTotal() const;

    /** @return Скидка в деньгах. */
    Money discountAmount() const;

    /** @return Итог к оплате: позиции минус скидка плюс доставка. */
    Money total() const;

    /** @return Общий вес заказа в граммах. */
    double totalWeightGrams() const;

    bool operator==(const Order& other) const;
    bool operator!=(const Order& other) const;

private:
    std::string number_;
    std::shared_ptr<Customer> customer_;
    std::shared_ptr<Restaurant> restaurant_;
    std::vector<OrderItem> items_;
    Address deliveryAddress_;
    GeoPoint deliveryPoint_;
    TimeInterval deliveryWindow_;
    int placedAtMinute_;
    OrderStatus status_;
    OrderHistory history_;
    std::shared_ptr<Courier> courier_;
    Money deliveryFee_;
    int discountPercent_;
};

}
