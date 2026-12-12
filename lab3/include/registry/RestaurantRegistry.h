#pragma once

#include <memory>
#include <string>
#include <vector>

#include "restaurants/Restaurant.h"

namespace delivery
{

/**
 * @brief Реестр ресторанов сервиса доставки.
 *
 * Владеет ресторанами через shared_ptr, ищет по названию.
 */
class RestaurantRegistry
{
public:
    /**
     * @brief Регистрирует ресторан.
     * @param restaurant Ресторан.
     * @throws InvalidDataException Если ресторан пуст или дубликат.
     */
    void registerRestaurant(std::shared_ptr<Restaurant> restaurant);

    /**
     * @brief Ищет ресторан по названию.
     * @param name Название.
     * @return Указатель или nullptr.
     */
    std::shared_ptr<Restaurant> findByName(const std::string& name) const;

    /**
     * @brief Отбирает рестораны, доставляющие в точку.
     * @param point Точка доставки.
     * @return Список подходящих ресторанов.
     */
    std::vector<std::shared_ptr<Restaurant>> deliveringTo(const GeoPoint& point) const;

    /** @return Все рестораны. */
    const std::vector<std::shared_ptr<Restaurant>>& restaurants() const;

    /** @return Число ресторанов. */
    std::size_t size() const;

    /** @brief Удаляет все записи. */
    void clear();

private:
    std::vector<std::shared_ptr<Restaurant>> restaurants_;
};

}
