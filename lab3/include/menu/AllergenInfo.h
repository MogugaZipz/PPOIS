#pragma once

#include <vector>

namespace delivery
{

/** @brief Аллерген блюда. */
enum class Allergen
{
    Gluten,
    Lactose,
    Nuts,
    Eggs,
    Fish,
    Soy
};

/**
 * @brief Набор аллергенов блюда.
 *
 * Объект-значение: множество без повторов. Проверяет пересечение
 * с набором аллергенов клиента.
 */
class AllergenInfo
{
public:
    /** @brief Пустой набор аллергенов. */
    AllergenInfo();

    /**
     * @brief Создаёт набор из списка.
     * @param allergens Список аллергенов; повторы игнорируются.
     */
    explicit AllergenInfo(std::vector<Allergen> allergens);

    /**
     * @brief Добавляет аллерген, если его ещё нет.
     * @param allergen Добавляемый аллерген.
     */
    void add(Allergen allergen);

    /** @return true, если аллерген входит в набор. */
    bool contains(Allergen allergen) const;

    /** @return true, если набор пуст. */
    bool isEmpty() const;

    /** @return Число аллергенов в наборе. */
    std::size_t size() const;

    /** @return Список аллергенов набора. */
    const std::vector<Allergen>& allergens() const;

    /**
     * @brief Пересечение с другим набором.
     * @param other Другой набор.
     * @return true, если есть общий аллерген.
     */
    bool conflictsWith(const AllergenInfo& other) const;

    bool operator==(const AllergenInfo& other) const;
    bool operator!=(const AllergenInfo& other) const;

private:
    std::vector<Allergen> allergens_;
};

}
