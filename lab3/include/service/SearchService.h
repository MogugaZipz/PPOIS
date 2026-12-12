#pragma once

#include <memory>
#include <string>
#include <vector>

#include "menu/AllergenInfo.h"
#include "menu/Dish.h"
#include "registry/CourierRegistry.h"
#include "registry/RestaurantRegistry.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Поисковый сервис по ресторанам и блюдам.
 *
 * Отбирает рестораны, доставляющие в точку, и блюда по критериям:
 * категория, максимальная цена, вегетарианность и безопасность
 * по аллергиям.
 */
class SearchService
{
public:
    /**
     * @brief Создаёт сервис.
     * @param restaurants Реестр ресторанов.
     */
    explicit SearchService(const RestaurantRegistry& restaurants);

    /**
     * @brief Рестораны, доставляющие в точку.
     * @param point Точка доставки.
     */
    std::vector<std::shared_ptr<Restaurant>> restaurantsDeliveringTo(const GeoPoint& point) const;

    /**
     * @brief Ищет блюда по названию во всех ресторанах.
     * @param dishName Часть названия блюда.
     * @return Пары «ресторан — блюдо».
     */
    std::vector<std::pair<std::shared_ptr<Restaurant>, const Dish*>> findDishesByName(
        const std::string& dishName) const;

    /**
     * @brief Отбирает блюда ресторана не дороже цены.
     * @param restaurant Ресторан.
     * @param maxPrice Максимальная цена.
     */
    std::vector<const Dish*> dishesCheaperThan(const Restaurant& restaurant,
                                               const Money& maxPrice) const;

    /**
     * @brief Отбирает вегетарианские блюда ресторана.
     * @param restaurant Ресторан.
     */
    std::vector<const Dish*> vegetarianDishes(const Restaurant& restaurant) const;

    /**
     * @brief Отбирает блюда ресторана без аллергенов клиента.
     * @param restaurant Ресторан.
     * @param allergies Аллергии клиента.
     */
    std::vector<const Dish*> dishesSafeForAllergies(const Restaurant& restaurant,
                                                    const AllergenInfo& allergies) const;

    /** @return Число выполненных поисков. */
    int queryCount() const;

private:
    const RestaurantRegistry& restaurants_;
    mutable int queryCount_;
};

}
