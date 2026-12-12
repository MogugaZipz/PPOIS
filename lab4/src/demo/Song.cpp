#include "demo/Song.h"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace demo
{

Song::Song(std::string title, int durationSeconds)
    : title_(std::move(title)),
      durationSeconds_(durationSeconds)
{
    if (title_.empty())
    {
        throw std::invalid_argument("Название песни не может быть пустым");
    }
    if (durationSeconds_ <= 0)
    {
        throw std::invalid_argument("Длительность песни должна быть положительной");
    }
}

const std::string& Song::title() const noexcept
{
    return title_;
}

int Song::durationSeconds() const noexcept
{
    return durationSeconds_;
}

bool Song::operator<(const Song& other) const noexcept
{
    if (title_ != other.title_)
    {
        return title_ < other.title_;
    }
    return durationSeconds_ < other.durationSeconds_;
}

bool Song::operator>(const Song& other) const noexcept
{
    return other < *this;
}

bool Song::operator<=(const Song& other) const noexcept
{
    return !(other < *this);
}

bool Song::operator>=(const Song& other) const noexcept
{
    return !(*this < other);
}

bool Song::operator==(const Song& other) const noexcept
{
    return title_ == other.title_ && durationSeconds_ == other.durationSeconds_;
}

bool Song::operator!=(const Song& other) const noexcept
{
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Song& song)
{
    os << song.title() << " (" << song.durationSeconds() << " сек.)";
    return os;
}

}
