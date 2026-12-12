#pragma once

#include <string>
#include <vector>

#include "order/PromoCode.h"

namespace delivery
{

/**
 * @brief Реестр промокодов.
 *
 * Хранит промокоды, ищет по коду, отклоняет дубликаты.
 */
class PromoRegistry
{
public:
    /**
     * @brief Добавляет промокод.
     * @param promo Промокод.
     * @throws InvalidDataException Если код-дубликат.
     */
    void addPromo(const PromoCode& promo);

    /**
     * @brief Ищет промокод по коду.
     * @param code Код.
     * @return Указатель или nullptr.
     */
    PromoCode* findByCode(const std::string& code);

    /**
     * @brief Ищет промокод по коду (только чтение).
     * @param code Код.
     * @return Указатель или nullptr.
     */
    const PromoCode* findByCode(const std::string& code) const;

    /** @return Все промокоды. */
    const std::vector<PromoCode>& promos() const;

    /** @return Число промокодов. */
    std::size_t size() const;

    /** @brief Удаляет все записи. */
    void clear();

private:
    std::vector<PromoCode> promos_;
};

}
