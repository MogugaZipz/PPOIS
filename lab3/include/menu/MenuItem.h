#pragma once

#include <string>

#include "menu/Dish.h"

namespace delivery
{

/**
 * @brief Позиция меню конкретного ресторана.
 *
 * Обёртка над блюдом с признаком доступности: блюдо может временно
 * закончиться, не покидая меню.
 */
class MenuItem
{
public:
    /**
     * @brief Создаёт доступную позицию меню.
     * @param dish Блюдо.
     */
    explicit MenuItem(Dish dish);

    /** @return Блюдо позиции. */
    const Dish& dish() const;

    /** @return Цена позиции. */
    const Money& price() const;

    /** @return true, если позиция доступна к заказу. */
    bool isAvailable() const;

    /**
     * @brief Меняет доступность позиции.
     * @param available Новое состояние.
     */
    void setAvailable(bool available);

    /**
     * @brief Помечает позицию закончившейся.
     */
    void markSoldOut();

    bool operator==(const MenuItem& other) const;
    bool operator!=(const MenuItem& other) const;

private:
    Dish dish_;
    bool available_;
};

}
