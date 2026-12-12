#pragma once

#include "value/GeoPoint.h"

namespace delivery
{

/**
 * @brief Точка маршрута доставки.
 *
 * Координата и минута суток, когда курьер должен быть в точке.
 */
class DeliveryStop
{
public:
    /**
     * @brief Создаёт точку маршрута.
     * @param point Координата.
     * @param plannedMinute Плановая минута суток.
     */
    DeliveryStop(GeoPoint point, int plannedMinute);

    /** @return Координата точки. */
    const GeoPoint& point() const;

    /** @return Плановая минута суток. */
    int plannedMinute() const;

    bool operator==(const DeliveryStop& other) const;
    bool operator!=(const DeliveryStop& other) const;

private:
    GeoPoint point_;
    int plannedMinute_;
};

}
