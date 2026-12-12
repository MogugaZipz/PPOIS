#pragma once

#include <iterator>
#include <type_traits>

#include "graph/GraphExceptions.h"
#include "graph/GraphNodes.h"

namespace graph
{

template <typename T>
class Graph;

/**
 * @brief Двунаправленный итератор по вершинам, смежным данной.
 *
 * Смежные вершины — другие концы рёбер из списка смежности вершины;
 * обход идёт по тому же списку, инкремент и декремент за O(1).
 * Разыменование даёт значение смежной вершины.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class AdjacentVertexIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату adjacentEnd(). */
    AdjacentVertexIteratorT() noexcept = default;

    reference operator*() const
    {
        requireValidPosition();
        return detail::otherEndOf(base_, current_)->value;
    }

    pointer operator->() const
    {
        requireValidPosition();
        return &detail::otherEndOf(base_, current_)->value;
    }

    AdjacentVertexIteratorT& operator++()
    {
        requireValidPosition();
        current_ = detail::nextIncidentOf(base_, current_);
        return *this;
    }

    AdjacentVertexIteratorT operator++(int)
    {
        AdjacentVertexIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    AdjacentVertexIteratorT& operator--()
    {
        if (current_ == nullptr)
        {
            if (base_ == nullptr || base_->lastIncident == nullptr)
            {
                throw IteratorException("Декремент итератора смежных вершин в пустом списке");
            }
            current_ = base_->lastIncident;
            return *this;
        }
        if (detail::prevIncidentOf(base_, current_) == nullptr)
        {
            throw IteratorException("Декремент итератора смежных вершин перед началом диапазона");
        }
        current_ = detail::prevIncidentOf(base_, current_);
        return *this;
    }

    AdjacentVertexIteratorT operator--(int)
    {
        AdjacentVertexIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const AdjacentVertexIteratorT& other) const noexcept
    {
        return base_ == other.base_ && current_ == other.current_;
    }

    bool operator!=(const AdjacentVertexIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    AdjacentVertexIteratorT(detail::VertexNode<T>* base, detail::EdgeNode<T>* edge) noexcept
        : base_(base),
          current_(edge)
    {
    }

    void requireValidPosition() const
    {
        if (current_ == nullptr || base_ == nullptr)
        {
            throw IteratorException("Операция с итератором смежных вершин за концом диапазона");
        }
    }

    detail::VertexNode<T>* base_ = nullptr;
    detail::EdgeNode<T>* current_ = nullptr;
};

}
