#pragma once

#include <string>

#include "value/Money.h"

namespace delivery
{

/**
 * @brief Промокод: скидка при выполнении условий.
 *
 * Минимальная сумма заказа, процент скидки и лимит активаций.
 * Использованный сверх лимита код перестаёт действовать.
 */
class PromoCode
{
public:
    /**
     * @brief Создаёт промокод.
     * @param code Код; не пустой.
     * @param discountPercent Скидка от 1 до 50.
     * @param minOrderKopecks Минимальная сумма заказа в копейках.
     * @param usageLimit Лимит активаций; положительный.
     * @throws InvalidDataException Если код пуст, лимит или скидка вне диапазона.
     */
    PromoCode(std::string code, int discountPercent, long long minOrderKopecks, int usageLimit);

    /** @return Код. */
    const std::string& code() const;

    /** @return Процент скидки. */
    int discountPercent() const;

    /** @return Минимальная сумма заказа. */
    Money minOrder() const;

    /** @return Лимит активаций. */
    int usageLimit() const;

    /** @return Число использований. */
    int usedCount() const;

    /**
     * @brief Проверяет применимость кода к сумме.
     * @param orderTotal Сумма заказа.
     * @throws InvalidPromoException Если лимит активаций исчерпан
     *         или сумма ниже минимальной.
     */
    void requireApplicableTo(const Money& orderTotal) const;

    /**
     * @brief Скидка по коду для суммы заказа.
     * @param orderTotal Сумма заказа.
     */
    Money discountFor(const Money& orderTotal) const;

    /**
     * @brief Отмечает использование кода.
     * @throws InvalidPromoException Если лимит исчерпан.
     */
    void markUsed();

    bool operator==(const PromoCode& other) const;
    bool operator!=(const PromoCode& other) const;

private:
    std::string code_;
    int discountPercent_;
    long long minOrderKopecks_;
    int usageLimit_;
    int usedCount_;
};

}
