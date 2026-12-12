#pragma once

#include <string>

#include "menu/Dish.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Позиция заказа: блюдо и количество.
 *
 * Хранит копию блюда на момент заказа — изменение меню не меняет
 * уже оформленный заказ. Подпозиция считает стоимость и вес.
 */
class OrderItem
{
public:
    /**
     * @brief Создаёт позицию заказа.
     * @param dish Блюдо.
     * @param quantity Количество; от 1.
     * @param comment Пожелание к блюду; может быть пустым.
     * @throws InvalidDataException Если количество меньше единицы.
     */
    OrderItem(Dish dish, int quantity, std::string comment);

    /** @return Блюдо позиции. */
    const Dish& dish() const;

    /** @return Количество порций. */
    int quantity() const;

    /** @return Пожелание к блюду. */
    const std::string& comment() const;

    /** @return true, если позиция с пожеланием. */
    bool hasComment() const;

    /** @return Стоимость позиции. */
    Money subtotal() const;

    /** @return Общий вес позиции в граммах. */
    double totalWeightGrams() const;

    bool operator==(const OrderItem& other) const;
    bool operator!=(const OrderItem& other) const;

private:
    Dish dish_;
    int quantity_;
    std::string comment_;
};

}
