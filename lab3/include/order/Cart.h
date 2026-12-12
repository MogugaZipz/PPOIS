#pragma once

#include <string>
#include <vector>

#include "menu/Dish.h"
#include "order/OrderItem.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Корзина клиента перед оформлением заказа.
 *
 * Накапливает позиции, считает стоимость и вес. Оформить заказ
 * можно только из непустой корзины.
 */
class Cart
{
public:
    /** @brief Пустая корзина. */
    Cart();

    /**
     * @brief Добавляет блюдо в корзину.
     *
     * Если блюдо уже лежит в корзине — количество складывается.
     * @param dish Блюдо.
     * @param quantity Количество; от 1.
     * @throws InvalidDataException Если количество меньше единицы.
     */
    void addItem(const Dish& dish, int quantity);

    /**
     * @brief Удаляет блюдо из корзины.
     * @param dishName Название блюда.
     * @throws DishNotFoundException Если блюда в корзине нет.
     */
    void removeItem(const std::string& dishName);

    /**
     * @brief Меняет количество блюда в корзине.
     * @param dishName Название блюда.
     * @param quantity Новое количество; от 1.
     * @throws DishNotFoundException Если блюда в корзине нет.
     * @throws InvalidDataException Если количество меньше единицы.
     */
    void setQuantity(const std::string& dishName, int quantity);

    /** @brief Очищает корзину. */
    void clear();

    /** @return true, если корзина пуста. */
    bool isEmpty() const;

    /** @return Число позиций в корзине. */
    std::size_t size() const;

    /** @return Позиции корзины. */
    const std::vector<OrderItem>& items() const;

    /** @return Стоимость всех позиций. */
    Money itemsTotal() const;

    /** @return Общий вес корзины в граммах. */
    double totalWeightGrams() const;

    /**
     * @brief Проверяет аллергены корзины.
     * @return Набор аллергенов всех блюд корзины.
     */
    AllergenInfo collectAllergens() const;

    /**
     * @brief Ищет позицию по названию блюда.
     * @param dishName Название блюда.
     * @return Указатель на позицию или nullptr.
     */
    const OrderItem* findItem(const std::string& dishName) const;

    /**
     * @brief Ищет позицию для изменения.
     * @param dishName Название блюда.
     * @return Указатель на позицию или nullptr.
     */
    OrderItem* findItem(const std::string& dishName);

private:
    std::vector<OrderItem> items_;
};

}
