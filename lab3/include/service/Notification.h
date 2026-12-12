#pragma once

#include <string>

namespace delivery
{

/**
 * @brief Уведомление клиента о событии заказа.
 *
 * Неизменяемая запись: адресат, текст и минута суток.
 */
class Notification
{
public:
    /**
     * @brief Создаёт уведомление.
     * @param recipientPhone Телефон адресата.
     * @param message Текст; не пустой.
     * @param atMinute Минута суток.
     * @throws InvalidDataException Если телефон или текст пусты.
     */
    Notification(std::string recipientPhone, std::string message, int atMinute);

    /** @return Телефон адресата. */
    const std::string& recipientPhone() const;

    /** @return Текст уведомления. */
    const std::string& message() const;

    /** @return Минута суток. */
    int atMinute() const;

    bool operator==(const Notification& other) const;
    bool operator!=(const Notification& other) const;

private:
    std::string recipientPhone_;
    std::string message_;
    int atMinute_;
};

}
