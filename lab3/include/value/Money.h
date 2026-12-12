#pragma once

#include <iosfwd>

namespace delivery
{

/**
 * @brief Денежная сумма в копейках.
 *
 * Неизменяемый объект-значение: арифметика без потери точности,
 * отрицательные суммы запрещены (кроме явных вычислений скидки —
 * для этого есть minusOrZero).
 */
class Money
{
public:
    /**
     * @brief Создаёт сумму из целого числа рублей.
     * @param rubles Число рублей; не отрицательное.
     * @throws InvalidDataException Если число рублей отрицательно.
     */
    static Money fromRubles(long long rubles);

    /**
     * @brief Создаёт сумму из копеек.
     * @param kopecks Число копеек; не отрицательное.
     * @throws InvalidDataException Если число копеек отрицательно.
     */
    static Money fromKopecks(long long kopecks);

    /** @brief Нулевая сумма. */
    Money();

    /** @return Число копеек. */
    long long kopecks() const;

    /** @return true, если сумма равна нулю. */
    bool isZero() const;

    /**
     * @brief Сложение сумм.
     * @param other Прибавляемая сумма.
     */
    Money plus(const Money& other) const;

    /**
     * @brief Вычитание сумм; отрицательный результат невозможен.
     * @param other Вычитаемая сумма.
     * @throws InvalidDataException Если результат отрицателен.
     */
    Money minus(const Money& other) const;

    /**
     * @brief Вычитание с насыщением нулем: меньше нуля не бывает.
     * @param other Вычитаемая сумма.
     */
    Money minusOrZero(const Money& other) const;

    /**
     * @brief Доля суммы в процентах с округлением вверх.
     * @param percent Процент от 0 до 100.
     * @throws InvalidDataException Если процент вне диапазона.
     */
    Money percentOf(int percent) const;

    bool operator<(const Money& other) const;
    bool operator==(const Money& other) const;
    bool operator!=(const Money& other) const;

    /** @brief Печатает сумму в формате «12.34 руб.» */
    friend std::ostream& operator<<(std::ostream& os, const Money& money);

private:
    explicit Money(long long kopecks);

    long long kopecks_;
};

}
