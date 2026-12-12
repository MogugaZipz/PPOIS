#pragma once

#include <string>
#include <vector>

#include "menu/AllergenInfo.h"
#include "menu/Ingredient.h"
#include "menu/NutritionalValue.h"
#include "value/Money.h"

namespace delivery
{

/** @brief Категория блюда в меню. */
enum class DishCategory
{
    Soup,
    Main,
    Side,
    Salad,
    Dessert,
    Drink,
    Snack
};

/**
 * @brief Блюдо: карточка для меню ресторана.
 *
 * Неизменяемое описание: название, состав, цена, вес, пищевая
 * ценность, аллергены, острота и вегетарианность.
 */
class Dish
{
public:
    /**
     * @brief Создаёт блюдо.
     * @param name Название; не пустое.
     * @param category Категория меню.
     * @param price Цена; не отрицательная.
     * @param weightGrams Вес порции; положительный.
     * @param nutrition Пищевая ценность на 100 грамм.
     * @param allergens Аллергены блюда.
     * @param spicyLevel Острота от 0 до 3.
     * @param isVegetarian Вегетарианское ли блюдо.
     * @throws InvalidDataException Если название пусто, вес или
     *         острота вне диапазона.
     */
    Dish(std::string name, DishCategory category, Money price, double weightGrams,
         NutritionalValue nutrition, AllergenInfo allergens, int spicyLevel, bool isVegetarian);

    /**
     * @brief Создаёт блюдо без ингредиентов.
     * @param name Название.
     * @param category Категория.
     * @param price Цена.
     * @param weightGrams Вес порции.
     * @param nutrition Пищевая ценность.
     * @param allergens Аллергены.
     * @param spicyLevel Острота.
     * @param isVegetarian Вегетарианность.
     */
    static Dish simple(std::string name, DishCategory category, Money price, double weightGrams,
                       NutritionalValue nutrition, AllergenInfo allergens, int spicyLevel,
                       bool isVegetarian);

    /**
     * @brief Добавляет ингредиент в состав.
     * @param ingredient Ингредиент.
     */
    void addIngredient(const Ingredient& ingredient);

    /** @return Название блюда. */
    const std::string& name() const;

    /** @return Категория меню. */
    DishCategory category() const;

    /** @return Цена блюда. */
    const Money& price() const;

    /** @return Вес порции в граммах. */
    double weightGrams() const;

    /** @return Пищевая ценность на 100 грамм. */
    const NutritionalValue& nutrition() const;

    /** @return Пищевая ценность всей порции. */
    NutritionalValue portionNutrition() const;

    /** @return Аллергены блюда. */
    const AllergenInfo& allergens() const;

    /** @return Острота от 0 до 3. */
    int spicyLevel() const;

    /** @return true, если блюдо вегетарианское. */
    bool isVegetarian() const;

    /** @return Состав блюда. */
    const std::vector<Ingredient>& ingredients() const;

    bool operator==(const Dish& other) const;
    bool operator!=(const Dish& other) const;

private:
    std::string name_;
    DishCategory category_;
    Money price_;
    double weightGrams_;
    NutritionalValue nutrition_;
    AllergenInfo allergens_;
    int spicyLevel_;
    bool isVegetarian_;
    std::vector<Ingredient> ingredients_;
};

}
