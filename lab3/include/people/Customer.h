#pragma once

#include <string>

#include "menu/AllergenInfo.h"
#include "value/Address.h"
#include "value/ContactInfo.h"
#include "value/GeoPoint.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Клиент сервиса доставки.
 *
 * Базовый класс клиента: контакт, адрес и координаты доставки,
 * аллергии, история и базовая лояльность. Наследник
 * CorporateCustomer переопределяет расчёт скидки.
 */
class Customer
{
public:
    /**
     * @brief Создаёт клиента.
     * @param name Имя; не пустое.
     * @param contact Контактные данные.
     * @param address Адрес доставки.
     * @param location Координаты адреса.
     * @param allergies Аллергии клиента.
     * @throws InvalidDataException Если имя пусто.
     */
    Customer(std::string name, ContactInfo contact, Address address, GeoPoint location,
             AllergenInfo allergies);

    /** @brief Виртуальный деструктор для наследования. */
    virtual ~Customer() = default;

    /** @return Имя клиента. */
    const std::string& name() const;

    /** @return Контактные данные. */
    const ContactInfo& contact() const;

    /** @return Адрес доставки по умолчанию. */
    const Address& address() const;

    /** @return Координаты адреса. */
    const GeoPoint& location() const;

    /** @return Аллергии клиента. */
    const AllergenInfo& allergies() const;

    /**
     * @brief Проверяет конфликт блюда с аллергиями.
     * @param dishAllergens Аллергены блюда.
     * @return true, если у клиента аллергия на состав.
     */
    bool hasAllergyConflict(const AllergenInfo& dishAllergens) const;

    /**
     * @brief Отмечает завершённый заказ в истории клиента.
     */
    void recordCompletedOrder();

    /** @return Число завершённых заказов. */
    int completedOrders() const;

    /**
     * @brief Скидка клиента за лояльность.
     *
     * Базовая версия: 2% за каждые 5 заказов, максимум 10%.
     * @return Процент скидки от 0 до 10.
     */
    virtual int loyaltyDiscountPercent() const;

    /**
     * @brief Накопленные баллы лояльности.
     * @param earned Начисленные за заказ баллы.
     */
    void addLoyaltyPoints(int earned);

    /** @return Баллы лояльности. */
    int loyaltyPoints() const;

    bool operator==(const Customer& other) const;
    bool operator!=(const Customer& other) const;

protected:
    /** @brief Уровень лояльности: 2% за каждые 5 заказов. */
    int loyaltySteps() const;

private:
    std::string name_;
    ContactInfo contact_;
    Address address_;
    GeoPoint location_;
    AllergenInfo allergies_;
    int completedOrders_;
    int loyaltyPoints_;
};

}
