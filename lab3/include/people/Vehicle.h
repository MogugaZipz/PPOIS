#pragma once

#include <string>

namespace delivery
{

/** @brief Транспорт курьера. */
enum class VehicleType
{
    Foot,
    Bicycle,
    Scooter,
    Car
};

/**
 * @brief Транспорт курьера.
 *
 * Тип, грузоподъёмность и необязательный номер. Ограничивает вес
 * заказа, который курьер может везти.
 */
class Vehicle
{
public:
    /**
     * @brief Создаёт транспорт.
     * @param type Тип транспорта.
     * @param maxWeightKg Грузоподъёмность; положительная.
     * @param plate Номер; пустой для пеших и велосипедных курьеров.
     * @throws InvalidDataException Если грузоподъёмность не положительна.
     */
    Vehicle(VehicleType type, double maxWeightKg, std::string plate);

    /** @return Тип транспорта. */
    VehicleType type() const;

    /** @return Грузоподъёмность в килограммах. */
    double maxWeightKg() const;

    /** @return Номер; пустой, если транспорта нет. */
    const std::string& plate() const;

    /**
     * @brief Проверяет, везёт ли транспорт вес.
     * @param weightKg Вес заказа.
     */
    bool canCarry(double weightKg) const;

    bool operator==(const Vehicle& other) const;
    bool operator!=(const Vehicle& other) const;

private:
    VehicleType type_;
    double maxWeightKg_;
    std::string plate_;
};

}
