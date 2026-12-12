#pragma once

#include <array>

#include "value/TimeInterval.h"

namespace delivery
{

/**
 * @brief Недельный график работы.
 *
 * Семь интервалов — по одному на день недели, с понедельника по
 * воскресенье. Пустой интервал означает выходной.
 */
class WorkingHours
{
public:
    /** @brief График без рабочих дней. */
    WorkingHours();

    /**
     * @brief Задаёт интервал дня недели.
     * @param dayOfWeek День от 0 (понедельник) до 6 (воскресенье).
     * @param interval Интервал работы; пустой интервал — выходной.
     * @throws InvalidDataException Если день вне диапазона.
     */
    void setDay(int dayOfWeek, const TimeInterval& interval);

    /**
     * @brief Интервал дня недели.
     * @param dayOfWeek День от 0 до 6.
     * @throws InvalidDataException Если день вне диапазона.
     */
    const TimeInterval& day(int dayOfWeek) const;

    /**
     * @brief Проверка, что в заданную минуту день открыт.
     * @param dayOfWeek День от 0 до 6.
     * @param minutes Минута суток.
     */
    bool isOpenAt(int dayOfWeek, int minutes) const;

    /** @return Число рабочих дней в неделе. */
    int workingDayCount() const;

    bool operator==(const WorkingHours& other) const;
    bool operator!=(const WorkingHours& other) const;

private:
    static void requireValidDay(int dayOfWeek);

    std::array<TimeInterval, 7> days_;
};

}
