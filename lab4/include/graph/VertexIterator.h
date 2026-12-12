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
 * @brief Двунаправленный итератор по вершинам графа.
 *
 * Список вершин ортогональной структуры двусвязный, поэтому инкремент
 * и декремент работают за O(1). Константная модификация порождается
 * параметром шаблона: разыменование даёт const T&.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class VertexIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату verticesEnd(). */
    VertexIteratorT() noexcept = default;

    reference operator*() const
    {
        requireValidPosition();
        return current_->value;
    }

    pointer operator->() const
    {
        requireValidPosition();
        return &current_->value;
    }

    VertexIteratorT& operator++()
    {
        requireValidPosition();
        current_ = current_->next;
        return *this;
    }

    VertexIteratorT operator++(int)
    {
        VertexIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    VertexIteratorT& operator--()
    {
        if (current_ == nullptr)
        {
            if (tail_ == nullptr)
            {
                throw IteratorException("Декремент итератора вершин в пустом графе");
            }
            current_ = tail_;
            return *this;
        }
        if (current_->prev == nullptr)
        {
            throw IteratorException("Декремент итератора вершин перед началом диапазона");
        }
        current_ = current_->prev;
        return *this;
    }

    VertexIteratorT operator--(int)
    {
        VertexIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const VertexIteratorT& other) const noexcept
    {
        return current_ == other.current_;
    }

    bool operator!=(const VertexIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    VertexIteratorT(detail::VertexNode<T>* head, detail::VertexNode<T>* tail,
                    detail::VertexNode<T>* current) noexcept
        : head_(head),
          tail_(tail),
          current_(current)
    {
    }

    void requireValidPosition() const
    {
        if (current_ == nullptr)
        {
            throw IteratorException("Операция с итератором вершин за концом диапазона");
        }
    }

    detail::VertexNode<T>* head_ = nullptr;
    detail::VertexNode<T>* tail_ = nullptr;
    detail::VertexNode<T>* current_ = nullptr;
};

}
