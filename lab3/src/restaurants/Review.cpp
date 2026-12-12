#include "restaurants/Review.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMinStars = 1;
constexpr int kMaxStars = 5;

} // namespace

Review::Review(std::string authorName, int stars, std::string text)
    : authorName_(std::move(authorName)),
      stars_(stars),
      text_(std::move(text))
{
    if (authorName_.empty())
    {
        throw InvalidDataException("Имя автора отзыва не может быть пустым");
    }
    if (stars_ < kMinStars || stars_ > kMaxStars)
    {
        throw InvalidDataException("Оценка отзыва должна быть от 1 до 5 звёзд");
    }
}

const std::string& Review::authorName() const
{
    return authorName_;
}

int Review::stars() const
{
    return stars_;
}

const std::string& Review::text() const
{
    return text_;
}

bool Review::hasText() const
{
    return !text_.empty();
}

bool Review::operator==(const Review& other) const
{
    return authorName_ == other.authorName_ && stars_ == other.stars_ && text_ == other.text_;
}

bool Review::operator!=(const Review& other) const
{
    return !(*this == other);
}

}
