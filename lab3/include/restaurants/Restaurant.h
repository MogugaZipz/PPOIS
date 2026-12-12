#pragma once

#include <string>
#include <vector>

#include "delivery/DeliveryZone.h"
#include "menu/ComboOffer.h"
#include "menu/Dish.h"
#include "menu/Menu.h"
#include "restaurants/Kitchen.h"
#include "restaurants/Review.h"
#include "value/Address.h"
#include "value/GeoPoint.h"
#include "value/Money.h"
#include "value/Rating.h"
#include "value/WorkingHours.h"

namespace delivery
{

/** @brief Состояние ресторана. */
enum class RestaurantStatus
{
    Open,
    Paused,
    Closed
};

/**
 * @brief Ресторан: меню, кухня, зоны доставки и рейтинг.
 *
 * Управляет состоянием (открыт, приостановлен, закрыт), добавляет
 * блюда в меню, считает плату за доставку по зоне и собирает отзывы.
 */
class Restaurant
{
public:
    /**
     * @brief Создаёт ресторан.
     * @param name Название; не пустое.
     * @param address Адрес ресторана.
     * @param location Точка на карте.
     * @param hours Недельный график работы.
     * @throws InvalidDataException Если название пусто.
     */
    Restaurant(std::string name, Address address, GeoPoint location, WorkingHours hours);

    /** @return Название ресторана. */
    const std::string& name() const;

    /** @return Адрес ресторана. */
    const Address& address() const;

    /** @return Точка на карте. */
    const GeoPoint& location() const;

    /** @return График работы. */
    const WorkingHours& hours() const;

    /** @return Состояние ресторана. */
    RestaurantStatus status() const;

    /**
     * @brief Меняет состояние ресторана.
     * @param status Новое состояние.
     */
    void setStatus(RestaurantStatus status);

    /**
     * @brief Открывает ресторан.
     */
    void open();

    /**
     * @brief Приостанавливает приём заказов.
     */
    void pause();

    /**
     * @brief Проверяет, открыт ли ресторан в заданное время.
     * @param dayOfWeek День недели от 0 до 6.
     * @param minutes Минута суток.
     */
    bool isOpenAt(int dayOfWeek, int minutes) const;

    /**
     * @brief Добавляет блюдо в меню.
     * @param dish Блюдо.
     */
    void addDish(const Dish& dish);

    /**
     * @brief Удаляет блюдо из меню.
     * @param dishName Название блюда.
     */
    void removeDish(const std::string& dishName);

    /** @return Меню ресторана (только чтение). */
    const Menu& menu() const;

    /** @return Меню ресторана для управления. */
    Menu& menu();

    /**
     * @brief Добавляет комбо-предложение.
     * @param offer Комбо.
     */
    void addCombo(const ComboOffer& offer);

    /** @return Комбо-предложения ресторана. */
    const std::vector<ComboOffer>& combos() const;

    /**
     * @brief Добавляет зону доставки.
     * @param zone Зона.
     * @throws InvalidDataException Если зона с таким названием уже есть.
     */
    void addZone(const DeliveryZone& zone);

    /** @return Зоны доставки ресторана. */
    const std::vector<DeliveryZone>& zones() const;

    /**
     * @brief Плата за доставку в точку.
     * @param point Точка доставки.
     * @throws OutOfDeliveryZoneException Если точка вне всех зон.
     */
    Money deliveryFeeFor(const GeoPoint& point) const;

    /**
     * @brief Проверяет, доставляет ли ресторан в точку.
     * @param point Точка доставки.
     */
    bool deliversTo(const GeoPoint& point) const;

    /** @return Кухня ресторана. */
    Kitchen& kitchen();

    /** @return Кухня ресторана (только чтение). */
    const Kitchen& kitchen() const;

    /**
     * @brief Добавляет отзыв о заказе.
     * @param review Отзыв.
     */
    void addReview(const Review& review);

    /** @return Отзывы о ресторане. */
    const std::vector<Review>& reviews() const;

    /** @return Рейтинг ресторана. */
    const Rating& rating() const;

    bool operator==(const Restaurant& other) const;
    bool operator!=(const Restaurant& other) const;

private:
    std::string name_;
    Address address_;
    GeoPoint location_;
    WorkingHours hours_;
    RestaurantStatus status_;
    Menu menu_;
    std::vector<ComboOffer> combos_;
    std::vector<DeliveryZone> zones_;
    Kitchen kitchen_;
    std::vector<Review> reviews_;
    Rating rating_;
};

}
