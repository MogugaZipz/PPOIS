#pragma once

namespace delivery
{

/**
 * @brief Интервал времени внутри суток в минутах от полуночи.
 *
 * Неизменяемый объект-значение: минуты начала и конца, начало строго
 * меньше конца. Поддерживает пересечение и вложенность интервалов.
 */
class TimeInterval
{
public:
    /**
     * @brief Создаёт интервал.
     * @param startMinutes Минута начала, от 0 до 1439.
     * @param endMinutes Минута конца, от 1 до 1440.
     * @throws InvalidDataException Если границы вне диапазона или
     *         начало не меньше конца.
     */
    TimeInterval(int startMinutes, int endMinutes);

    /**
     * @brief Создаёт пустой интервал (выходной день).
     */
    TimeInterval();

    /** @return Минута начала. */
    int startMinutes() const;

    /** @return Минута конца. */
    int endMinutes() const;

    /** @return true, если интервал пуст (выходной). */
    bool isClosed() const;

    /** @return Длительность в минутах. */
    int duration() const;

    /**
     * @brief Проверка попадания минуты в интервал.
     * @param minutes Минута суток.
     */
    bool contains(int minutes) const;

    /**
     * @brief Проверка пересечения с другим интервалом.
     * @param other Другой интервал.
     */
    bool overlaps(const TimeInterval& other) const;

    bool operator==(const TimeInterval& other) const;
    bool operator!=(const TimeInterval& other) const;

private:
    int startMinutes_;
    int endMinutes_;
};

}
