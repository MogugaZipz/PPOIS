#pragma once

#include <string>
#include <vector>

#include "menu/Dish.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Комбо-предложение: набор блюд со скидкой.
 *
 * Цена комбо считается из цен входящих блюд за вычетом процента
 * скидки; скидка от 1 до 50 процентов.
 */
class ComboOffer
{
public:
    /**
     * @brief Создаёт комбо.
     * @param name Название; не пустое.
     * @param discountPercent Скидка от 1 до 50.
     * @throws InvalidDataException Если название пусто или скидка вне диапазона.
     */
    ComboOffer(std::string name, int discountPercent);

    /**
     * @brief Добавляет блюдо в комбо.
     * @param dish Блюдо.
     */
    void addDish(const Dish& dish);

    /** @return Название комбо. */
    const std::string& name() const;

    /** @return Процент скидки. */
    int discountPercent() const;

    /** @return Блюда комбо. */
    const std::vector<Dish>& dishes() const;

    /** @return Число блюд в комбо. */
    std::size_t dishCount() const;

    /**
     * @brief Содержит ли блюдо.
     * @param dishName Название блюда.
     */
    bool containsDish(const std::string& dishName) const;

    /**
     * @brief Цена комбо: сумма цен блюд со скидкой.
     * @throws InvalidDataException Если комбо пуст.
     */
    Money totalPrice() const;

    bool operator==(const ComboOffer& other) const;
    bool operator!=(const ComboOffer& other) const;

private:
    std::string name_;
    int discountPercent_;
    std::vector<Dish> dishes_;
};

}
