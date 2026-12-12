#pragma once

#include "value/Money.h"

namespace delivery
{

/**
 * @brief Программа лояльности: правила начисления баллов.
 *
 * Справочник: сколько баллов даётся за рубль заказа и какой
 * максимум баллов можно списать за один заказ.
 */
class LoyaltyProgram
{
public:
    /**
     * @brief Создаёт программу.
     * @param pointsPerRuble Баллы за каждый рубль заказа.
     * @param maxRedeemPercent Максимум списания от суммы, от 0 до 50.
     * @throws InvalidDataException Если параметры отрицательны.
     */
    LoyaltyProgram(int pointsPerRuble, int maxRedeemPercent);

    /** @return Баллы за рубль заказа. */
    int pointsPerRuble() const;

    /** @return Максимум списания в процентах. */
    int maxRedeemPercent() const;

    /**
     * @brief Баллы, начисляемые за сумму.
     * @param orderTotal Сумма заказа.
     */
    int pointsFor(const Money& orderTotal) const;

    /**
     * @brief Максимальная скидка баллами для суммы.
     * @param orderTotal Сумма заказа.
     */
    Money maxRedeemFor(const Money& orderTotal) const;

private:
    int pointsPerRuble_;
    int maxRedeemPercent_;
};

}
