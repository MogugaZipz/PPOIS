#pragma once

namespace delivery
{

/**
 * @brief Агрегированный рейтинг: сумма оценок и их число.
 *
 * Оценки — целые звёзды от 1 до 5. Средний рейтинг округляется
 * до половины звезды.
 */
class Rating
{
public:
    /** @brief Пустой рейтинг без оценок. */
    Rating();

    /**
     * @brief Добавляет оценку.
     * @param stars Звёзды от 1 до 5.
     * @throws InvalidDataException Если звёзды вне диапазона.
     */
    void addVote(int stars);

    /** @return Число оценок. */
    int count() const;

    /** @return Средний рейтинг от 0 до 5 (0 — без оценок). */
    double average() const;

    bool operator==(const Rating& other) const;
    bool operator!=(const Rating& other) const;

private:
    int sum_;
    int count_;
};

}
