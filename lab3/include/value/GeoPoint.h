#pragma once

namespace delivery
{

/**
 * @brief Географическая точка в градусах.
 *
 * Неизменяемый объект-значение: широта и долгота с проверкой
 * диапазонов. Расстояние между точками — по упрощённой формуле
 * гаверсинуса.
 */
class GeoPoint
{
public:
    /**
     * @brief Создаёт точку.
     * @param latitude Широта в градусах, от -90 до 90.
     * @param longitude Долгота в градусах, от -180 до 180.
     * @throws InvalidDataException Если координаты вне диапазона.
     */
    GeoPoint(double latitude, double longitude);

    /** @return Широта в градусах. */
    double latitude() const;

    /** @return Долгота в градусах. */
    double longitude() const;

    /**
     * @brief Расстояние до другой точки.
     * @param other Точка-цель.
     * @return Расстояние в километрах.
     */
    double distanceTo(const GeoPoint& other) const;

    bool operator==(const GeoPoint& other) const;
    bool operator!=(const GeoPoint& other) const;

private:
    double latitude_;
    double longitude_;
};

}
