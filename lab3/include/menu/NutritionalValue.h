#pragma once

namespace delivery
{

/**
 * @brief Пищевая ценность на 100 грамм продукта.
 *
 * Неизменяемый объект-значение: калории, белки, жиры и углеводы.
 * Отрицательные значения запрещены.
 */
class NutritionalValue
{
public:
    /** @brief Нулевая пищевая ценность. */
    NutritionalValue();

    /**
     * @brief Создаёт пищевую ценность.
     * @param calories Калории, ккал.
     * @param proteins Белки, граммы.
     * @param fats Жиры, граммы.
     * @param carbohydrates Углеводы, граммы.
     * @throws InvalidDataException Если любое значение отрицательно.
     */
    NutritionalValue(double calories, double proteins, double fats, double carbohydrates);

    /** @return Калории, ккал. */
    double calories() const;

    /** @return Белки, граммы. */
    double proteins() const;

    /** @return Жиры, граммы. */
    double fats() const;

    /** @return Углеводы, граммы. */
    double carbohydrates() const;

    /**
     * @brief Пересчёт ценности на заданный вес.
     * @param weightGrams Вес порции в граммах.
     * @throws InvalidDataException Если вес отрицателен.
     */
    NutritionalValue forWeight(double weightGrams) const;

    /**
     * @brief Сложение двух ценностей.
     * @param other Прибавляемая ценность.
     */
    NutritionalValue plus(const NutritionalValue& other) const;

    bool operator==(const NutritionalValue& other) const;
    bool operator!=(const NutritionalValue& other) const;

private:
    double calories_;
    double proteins_;
    double fats_;
    double carbohydrates_;
};

}
