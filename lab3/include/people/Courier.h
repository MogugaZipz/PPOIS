#pragma once

#include <string>

#include "people/Vehicle.h"
#include "value/ContactInfo.h"
#include "value/Money.h"
#include "value/GeoPoint.h"
#include "value/Rating.h"

namespace delivery
{

/** @brief Состояние курьера. */
enum class CourierStatus
{
    Offline,
    Available,
    Delivering
};

/**
 * @brief Курьер доставки.
 *
 * Транспорт, статус, зона работы и заработок. Находясь на доставке,
 * курьер не принимает новых заказов.
 */
class Courier
{
public:
    /**
     * @brief Создаёт курьера.
     * @param name Имя; не пустое.
     * @param contact Контактные данные.
     * @param vehicle Транспорт курьера.
     * @param maxDistanceKm Радиус работы в километрах; положительный.
     * @throws InvalidDataException Если имя пусто или радиус не положителен.
     */
    Courier(std::string name, ContactInfo contact, Vehicle vehicle, double maxDistanceKm);

    /** @return Имя курьера. */
    const std::string& name() const;

    /** @return Контактные данные. */
    const ContactInfo& contact() const;

    /** @return Транспорт курьера. */
    const Vehicle& vehicle() const;

    /** @return Радиус работы в километрах. */
    double maxDistanceKm() const;

    /** @return Состояние курьера. */
    CourierStatus status() const;

    /**
     * @brief Меняет состояние курьера.
     * @param status Новое состояние.
     */
    void setStatus(CourierStatus status);

    /**
     * @brief Проверяет, может ли курьер взять доставку.
     * @param pickup Точка ресторана.
     * @param drop Точка клиента.
     * @param orderWeightKg Вес заказа в килограммах.
     */
    bool canServe(const GeoPoint& pickup, const GeoPoint& drop, double orderWeightKg) const;

    /**
     * @brief Отмечает курьера ушедшим на доставку.
     */
    void assignToDelivery();

    /**
     * @brief Завершает доставку: освобождает курьера и платит ему.
     * @param payment Выплата курьеру.
     */
    void completeDelivery(Money payment);

    /** @return Заработок курьера за всё время. */
    const Money& earnings() const;

    /** @return Число завершённых доставок. */
    int completedDeliveries() const;

    /**
     * @brief Добавляет оценку работы курьера.
     * @param stars Звёзды от 1 до 5.
     */
    void addRating(int stars);

    /** @return Рейтинг курьера. */
    const Rating& rating() const;

    bool operator==(const Courier& other) const;
    bool operator!=(const Courier& other) const;

private:
    std::string name_;
    ContactInfo contact_;
    Vehicle vehicle_;
    double maxDistanceKm_;
    CourierStatus status_;
    Money earnings_;
    int completedDeliveries_;
    Rating rating_;
};

}
