#pragma once

#include <string>

namespace delivery
{

/**
 * @brief Контактные данные: телефон и электронная почта.
 *
 * Неизменяемый объект-значение. Телефон — в формате
 * «+375XXXXXXXXX», почта обязана содержать «@».
 */
class ContactInfo
{
public:
    /**
     * @brief Создаёт контакт.
     * @param phone Телефон в формате «+375XXXXXXXXX».
     * @param email Электронная почта с «@».
     * @throws InvalidDataException Если формат телефона или почты неверен.
     */
    ContactInfo(std::string phone, std::string email);

    /** @return Телефон. */
    const std::string& phone() const;

    /** @return Электронная почта. */
    const std::string& email() const;

    bool operator==(const ContactInfo& other) const;
    bool operator!=(const ContactInfo& other) const;

private:
    std::string phone_;
    std::string email_;
};

}
