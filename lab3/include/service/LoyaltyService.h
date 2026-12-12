#pragma once

#include <memory>

#include "order/Order.h"
#include "payment/LoyaltyProgram.h"

namespace delivery
{

/**
 * @brief Сервис программы лояльности.
 *
 * Начисляет баллы клиенту за доставленный заказ по правилам
 * программы.
 */
class LoyaltyService
{
public:
    /**
     * @brief Создаёт сервис.
     * @param program Программа лояльности.
     */
    explicit LoyaltyService(const LoyaltyProgram& program);

    /**
     * @brief Начисляет баллы за доставленный заказ.
     * @param order Доставленный заказ.
     * @throws InvalidDataException Если заказ ещё не доставлен.
     * @return Начисленные баллы.
     */
    int awardFor(const Order& order);

    /** @return Программа лояльности. */
    const LoyaltyProgram& program() const;

private:
    const LoyaltyProgram& program_;
};

}
