#pragma once

namespace delivery
{

/**
 * @brief Политика скидок заказа.
 *
 * Справочник: из чего складывается итоговая скидка — процент
 * клиента, промокод и максимум, который нельзя превысить.
 */
class DiscountPolicy
{
public:
    /**
     * @brief Создаёт политику.
     * @param maxTotalPercent Максимум итоговой скидки, от 0 до 50.
     * @throws InvalidDataException Если максимум вне диапазона.
     */
    explicit DiscountPolicy(int maxTotalPercent);

    /** @return Максимум итоговой скидки. */
    int maxTotalPercent() const;

    /**
     * @brief Итоговая скидка: сумма процентов, не выше максимума.
     * @param customerPercent Скидка клиента.
     * @param promoPercent Скидка промокода.
     */
    int combine(int customerPercent, int promoPercent) const;

    /**
     * @brief Применима ли скидка вообще.
     * @param percent Итоговый процент.
     */
    bool isApplicable(int percent) const;

private:
    int maxTotalPercent_;
};

}
