#include "service/Notification.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

Notification::Notification(std::string recipientPhone, std::string message, int atMinute)
    : recipientPhone_(std::move(recipientPhone)),
      message_(std::move(message)),
      atMinute_(atMinute)
{
    if (recipientPhone_.empty())
    {
        throw InvalidDataException("Телефон адресата не может быть пустым");
    }
    if (message_.empty())
    {
        throw InvalidDataException("Текст уведомления не может быть пустым");
    }
}

const std::string& Notification::recipientPhone() const
{
    return recipientPhone_;
}

const std::string& Notification::message() const
{
    return message_;
}

int Notification::atMinute() const
{
    return atMinute_;
}

bool Notification::operator==(const Notification& other) const
{
    return recipientPhone_ == other.recipientPhone_ && message_ == other.message_
        && atMinute_ == other.atMinute_;
}

bool Notification::operator!=(const Notification& other) const
{
    return !(*this == other);
}

}
