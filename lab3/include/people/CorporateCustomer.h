#pragma once

#include <string>

#include "people/Customer.h"

namespace delivery
{

/**
 * @brief Корпоративный клиент.
 *
 * Заказывает для компании: имеет собственную скидку по договору и
 * месячный лимит расходов. Итоговая скидка — максимум из
 * корпоративной и накопленной лояльности.
 */
class CorporateCustomer : public Customer
{
public:
    /**
     * @brief Создаёт корпоративного клиента.
     * @param name Имя контактного лица.
     * @param contact Контактные данные.
     * @param address Адрес компании.
     * @param location Координаты адреса.
     * @param allergies Аллергии сотрудников.
     * @param companyName Название компании; не пустое.
     * @param contractDiscountPercent Скидка по договору от 0 до 30.
     * @param monthlyLimitKopecks Месячный лимит расходов в копейках.
     * @throws InvalidDataException Если компания пуста или скидка вне диапазона.
     */
    CorporateCustomer(std::string name, ContactInfo contact, Address address, GeoPoint location,
                      AllergenInfo allergies, std::string companyName, int contractDiscountPercent,
                      long long monthlyLimitKopecks);

    /** @return Название компании. */
    const std::string& companyName() const;

    /** @return Скидка по договору. */
    int contractDiscountPercent() const;

    /** @return Месячный лимит расходов в копейках. */
    long long monthlyLimitKopecks() const;

    /**
     * @brief Списание расходов за заказ.
     * @param spent Сумма заказа.
     * @throws InvalidDataException Если месячный лимит исчерпан.
     */
    void chargeExpenses(Money spent);

    /** @return Израсходовано в текущем месяце в копейках. */
    long long spentThisMonthKopecks() const;

    /**
     * @brief Итоговая скидка: максимум из договорной и лояльности.
     */
    int loyaltyDiscountPercent() const override;

private:
    std::string companyName_;
    int contractDiscountPercent_;
    long long monthlyLimitKopecks_;
    long long spentThisMonthKopecks_;
};

}
