#pragma once

#include <memory>
#include <string>
#include <vector>

#include "people/Customer.h"

namespace delivery
{

/**
 * @brief Реестр клиентов сервиса доставки.
 *
 * Владеет клиентами через shared_ptr (полиморфные клиенты),
 * ищет по телефону, отклоняет дубликаты.
 */
class CustomerRegistry
{
public:
    /**
     * @brief Регистрирует клиента.
     * @param customer Клиент.
     * @throws InvalidDataException Если клиент пуст.
     * @throws DuplicateCustomerException Если телефон уже занят.
     */
    void registerCustomer(std::shared_ptr<Customer> customer);

    /**
     * @brief Ищет клиента по телефону.
     * @param phone Телефон.
     * @return Указатель или nullptr.
     */
    std::shared_ptr<Customer> findByPhone(const std::string& phone) const;

    /**
     * @brief Проверяет занятость телефона.
     * @param phone Телефон.
     */
    bool containsPhone(const std::string& phone) const;

    /** @return Все клиенты. */
    const std::vector<std::shared_ptr<Customer>>& customers() const;

    /** @return Число клиентов. */
    std::size_t size() const;

    /** @brief Удаляет все записи. */
    void clear();

private:
    std::vector<std::shared_ptr<Customer>> customers_;
};

}
