#pragma once

#include <string>

#include "value/Rating.h"

namespace delivery
{

/**
 * @brief Отзыв клиента на доставленный заказ.
 *
 * Оценка в звёздах и необязательный текст. Отзыв можно оставить
 * только один раз.
 */
class Review
{
public:
    /**
     * @brief Создаёт отзыв.
     * @param authorName Имя автора; не пустое.
     * @param stars Звёзды от 1 до 5.
     * @param text Текст отзыва; может быть пустым.
     * @throws InvalidDataException Если имя пусто или звёзды вне диапазона.
     */
    Review(std::string authorName, int stars, std::string text);

    /** @return Имя автора. */
    const std::string& authorName() const;

    /** @return Звёзды отзыва. */
    int stars() const;

    /** @return Текст отзыва. */
    const std::string& text() const;

    /** @return true, если отзыв с текстом. */
    bool hasText() const;

    bool operator==(const Review& other) const;
    bool operator!=(const Review& other) const;

private:
    std::string authorName_;
    int stars_;
    std::string text_;
};

}
