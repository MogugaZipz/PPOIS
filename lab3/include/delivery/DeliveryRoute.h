#pragma once

#include <string>
#include <vector>

#include "delivery/DeliveryStop.h"

namespace delivery
{

/**
 * @brief Маршрут доставки: от ресторана к клиенту.
 *
 * Список точек с плановым временем. Считает длину пути по
 * прямой между соседними точками.
 */
class DeliveryRoute
{
public:
    /**
     * @brief Создаёт маршрут.
     * @param orderNumber Номер заказа.
     * @param stops Точки маршрута; минимум две.
     * @throws InvalidDataException Если номер пуст или точек меньше двух.
     */
    DeliveryRoute(std::string orderNumber, std::vector<DeliveryStop> stops);

    /** @return Номер заказа маршрута. */
    const std::string& orderNumber() const;

    /** @return Точки маршрута. */
    const std::vector<DeliveryStop>& stops() const;

    /** @return Число точек маршрута. */
    std::size_t stopCount() const;

    /**
     * @brief Длина маршрута по прямой.
     * @return Километры между соседними точками.
     */
    double lengthKm() const;

    /**
     * @brief Оценка времени маршрута.
     * @param speedKmh Средняя скорость; положительная.
     * @return Минуты в пути с округлением вверх.
     * @throws InvalidDataException Если скорость не положительна.
     */
    int estimatedMinutes(double speedKmh) const;

    bool operator==(const DeliveryRoute& other) const;
    bool operator!=(const DeliveryRoute& other) const;

private:
    std::string orderNumber_;
    std::vector<DeliveryStop> stops_;
};

}
