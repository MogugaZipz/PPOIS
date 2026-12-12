#pragma once

#include <string>

namespace delivery
{

/**
 * @brief Ингредиент в составе блюда.
 *
 * Неизменяемый объект-значение: название и вес в граммах.
 */
class Ingredient
{
public:
    /**
     * @brief Создаёт ингредиент.
     * @param name Название; не пустое.
     * @param weightGrams Вес в граммах; положительный.
     * @throws InvalidDataException Если название пусто или вес не положителен.
     */
    Ingredient(std::string name, double weightGrams);

    /** @return Название ингредиента. */
    const std::string& name() const;

    /** @return Вес в граммах. */
    double weightGrams() const;

    bool operator==(const Ingredient& other) const;
    bool operator!=(const Ingredient& other) const;

private:
    std::string name_;
    double weightGrams_;
};

}
