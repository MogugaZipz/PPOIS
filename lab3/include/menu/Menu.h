#pragma once

#include <string>
#include <vector>

#include "menu/Dish.h"
#include "menu/MenuItem.h"

namespace delivery
{

/**
 * @brief Меню ресторана.
 *
 * Список позиций с поиском по названию, фильтром по категории
 * и подсчётом доступных блюд.
 */
class Menu
{
public:
    /**
     * @brief Добавляет блюдо в меню.
     * @param dish Блюдо.
     * @throws InvalidDataException Если блюдо с таким названием уже есть.
     */
    void addDish(const Dish& dish);

    /**
     * @brief Удаляет блюдо из меню.
     * @param name Название блюда.
     * @throws DishNotFoundException Если блюда нет.
     */
    void removeDish(const std::string& name);

    /**
     * @brief Ищет позицию меню по названию блюда.
     * @param name Название.
     * @return Указатель на позицию или nullptr.
     */
    MenuItem* findItem(const std::string& name);

    /**
     * @brief Константный поиск позиции по названию.
     * @param name Название.
     * @return Указатель на позицию или nullptr.
     */
    const MenuItem* findItem(const std::string& name) const;

    /**
     * @brief Проверяет наличие блюда.
     * @param name Название блюда.
     */
    bool containsDish(const std::string& name) const;

    /**
     * @brief Отбирает блюда категории.
     * @param category Категория меню.
     * @return Указатели на позиции категории.
     */
    std::vector<const MenuItem*> itemsByCategory(DishCategory category) const;

    /**
     * @brief Отбирает доступные позиции.
     * @return Указатели на доступные позиции.
     */
    std::vector<const MenuItem*> availableItems() const;

    /** @return Число позиций в меню. */
    std::size_t size() const;

    /** @return true, если меню пусто. */
    bool isEmpty() const;

    /** @return Число доступных позиций. */
    int availableCount() const;

    /** @return Все позиции меню. */
    const std::vector<MenuItem>& items() const;

private:
    std::vector<MenuItem>::const_iterator findIterator(const std::string& name) const;
    std::vector<MenuItem>::iterator findIterator(const std::string& name);

    std::vector<MenuItem> items_;
};

}
