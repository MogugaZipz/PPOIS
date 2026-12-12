#pragma once

#include <iosfwd>
#include <utility>

namespace graph
{

/**
 * @brief Неориентированное ребро графа — пара значений вершин.
 *
 * Обёртка смыслового аналога std::pair<T, T>: хранит копии значений
 * вершин-концов в нормализованном порядке (меньшее — первым), поэтому
 * ребро {a, b} равно ребру {b, a}. Неизменяемый объект-значение;
 * упорядочение лексикографическое.
 *
 * @tparam T Тип значения вершины; требуются operator< и operator==.
 */
template <typename T>
class Edge
{
public:
    /**
     * @brief Создаёт ребро из двух значений.
     * @param first Значение одного конца.
     * @param second Значение другого конца.
     */
    Edge(T first, T second);

    /** @return Меньшее значение пары. */
    const T& first() const noexcept;

    /** @return Большее значение пары. */
    const T& second() const noexcept;

    bool operator==(const Edge& other) const;

    bool operator!=(const Edge& other) const;

    bool operator<(const Edge& other) const;

private:
    T low_;
    T high_;
};

/**
 * @brief Печатает ребро в виде «a -- b».
 *
 * Требуется operator<< для типа T.
 */
template <typename T>
std::ostream& operator<<(std::ostream& os, const Edge<T>& edge);

template <typename T>
Edge<T>::Edge(T first, T second)
{
    if (second < first)
    {
        low_ = std::move(second);
        high_ = std::move(first);
    }
    else
    {
        low_ = std::move(first);
        high_ = std::move(second);
    }
}

template <typename T>
const T& Edge<T>::first() const noexcept
{
    return low_;
}

template <typename T>
const T& Edge<T>::second() const noexcept
{
    return high_;
}

template <typename T>
bool Edge<T>::operator==(const Edge& other) const
{
    return low_ == other.low_ && high_ == other.high_;
}

template <typename T>
bool Edge<T>::operator!=(const Edge& other) const
{
    return !(*this == other);
}

template <typename T>
bool Edge<T>::operator<(const Edge& other) const
{
    if (low_ < other.low_)
    {
        return true;
    }
    if (other.low_ < low_)
    {
        return false;
    }
    return high_ < other.high_;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Edge<T>& edge)
{
    os << edge.first() << " -- " << edge.second();
    return os;
}

}
