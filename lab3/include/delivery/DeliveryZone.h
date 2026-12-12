#pragma once

#include <string>

#include "value/GeoPoint.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Зона доставки: круг на карте со своей ценой.
 *
 * Центр зоны, радиус в километрах и плата за доставку в зону.
 * Проверяет попадание точки в зону.
 */
class DeliveryZone
{
public:
    /**
     * @brief Создаёт зону.
     * @param name Название зоны; не пустое.
     * @param center Центр зоны.
     * @param radiusKm Радиус в километрах; положительный.
     * @param fee Плата за доставку.
     * @throws InvalidDataException Если название пусто или радиус
     *         не положителен.
     */
    DeliveryZone(std::string name, GeoPoint center, double radiusKm, Money fee);

    /** @return Название зоны. */
    const std::string& name() const;

    /** @return Центр зоны. */
    const GeoPoint& center() const;

    /** @return Радиус в километрах. */
    double radiusKm() const;

    /** @return Плата за доставку в зону. */
    const Money& fee() const;

    /**
     * @brief Проверяет попадание точки в зону.
     * @param point Точка на карте.
     */
    bool contains(const GeoPoint& point) const;

    bool operator==(const DeliveryZone& other) const;
    bool operator!=(const DeliveryZone& other) const;

private:
    std::string name_;
    GeoPoint center_;
    double radiusKm_;
    Money fee_;
};

}
