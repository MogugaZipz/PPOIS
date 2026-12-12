#pragma once

#include <iosfwd>
#include <string>

namespace demo
{

/**
 * @brief Демонстрационный пользовательский тип для обобщённых алгоритмов.
 *
 * Песня с названием и длительностью в секундах. Реализует operator< и
 * operator== (через них C++20 выводит весь набор сравнений), поэтому
 * подходит и как элемент сортируемого диапазона, и как значение
 * вершины графа.
 */
class Song
{
public:
    /**
     * @brief Создаёт песню.
     * @param title Название; не может быть пустым.
     * @param durationSeconds Длительность; положительная.
     * @throws std::invalid_argument Если название пусто или длительность
     *         не положительна.
     */
    Song(std::string title, int durationSeconds);

    /** @return Название песни. */
    const std::string& title() const noexcept;

    /** @return Длительность в секундах. */
    int durationSeconds() const noexcept;

    /** @brief Порядок: название, затем длительность. */
    bool operator<(const Song& other) const noexcept;
    bool operator>(const Song& other) const noexcept;
    bool operator<=(const Song& other) const noexcept;
    bool operator>=(const Song& other) const noexcept;

    bool operator==(const Song& other) const noexcept;
    bool operator!=(const Song& other) const noexcept;

private:
    std::string title_;
    int durationSeconds_;
};

/** @brief Печатает песню в виде «Название (N сек.)». */
std::ostream& operator<<(std::ostream& os, const Song& song);

}
