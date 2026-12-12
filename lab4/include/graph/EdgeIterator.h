#pragma once

#include <iterator>

#include "graph/Edge.h"
#include "graph/GraphExceptions.h"
#include "graph/GraphNodes.h"

namespace graph
{

template <typename T>
class Graph;

/**
 * @brief Двунаправленный итератор по всем рёбрам графа.
 *
 * Обходит сквозной двусвязный список рёбер в порядке добавления;
 * разыменование даёт ребро-пару значений Edge<T>. Инкремент и декремент
 * работают за O(1).
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class EdgeIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = Edge<T>;
    using reference = Edge<T>;
    using pointer = void;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату edgesEnd(). */
    EdgeIteratorT() noexcept = default;

    Edge<T> operator*() const
    {
        requireValidPosition();
        return Edge<T>(current_->first->value, current_->second->value);
    }

    EdgeIteratorT& operator++()
    {
        requireValidPosition();
        current_ = current_->nextAll;
        return *this;
    }

    EdgeIteratorT operator++(int)
    {
        EdgeIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    EdgeIteratorT& operator--()
    {
        if (current_ == nullptr)
        {
            if (last_ == nullptr)
            {
                throw IteratorException("Декремент итератора рёбер в графе без рёбер");
            }
            current_ = last_;
            return *this;
        }
        if (current_->prevAll == nullptr)
        {
            throw IteratorException("Декремент итератора рёбер перед началом диапазона");
        }
        current_ = current_->prevAll;
        return *this;
    }

    EdgeIteratorT operator--(int)
    {
        EdgeIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const EdgeIteratorT& other) const noexcept
    {
        return current_ == other.current_;
    }

    bool operator!=(const EdgeIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    EdgeIteratorT(detail::EdgeNode<T>* first, detail::EdgeNode<T>* last,
                  detail::EdgeNode<T>* current) noexcept
        : first_(first),
          last_(last),
          current_(current)
    {
    }

    void requireValidPosition() const
    {
        if (current_ == nullptr)
        {
            throw IteratorException("Операция с итератором рёбер за концом диапазона");
        }
    }

    detail::EdgeNode<T>* first_ = nullptr;
    detail::EdgeNode<T>* last_ = nullptr;
    detail::EdgeNode<T>* current_ = nullptr;
};

}
