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
 * @brief Двунаправленный итератор по рёбрам, инцидентным вершине.
 *
 * В неориентированном графе инцидентные рёбра вершины — это её список
 * смежности ортогональной структуры: узел ребра связан с вершиной
 * парой first- или second-связей, и переход выбирает нужную пару.
 * Инкремент и декремент работают за O(1).
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class IncidentEdgeIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = Edge<T>;
    using reference = Edge<T>;
    using pointer = void;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату incidentEdgesEnd(). */
    IncidentEdgeIteratorT() noexcept = default;

    Edge<T> operator*() const
    {
        requireValidPosition();
        return Edge<T>(base_->value, detail::otherEndOf(base_, current_)->value);
    }

    IncidentEdgeIteratorT& operator++()
    {
        requireValidPosition();
        current_ = detail::nextIncidentOf(base_, current_);
        return *this;
    }

    IncidentEdgeIteratorT operator++(int)
    {
        IncidentEdgeIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    IncidentEdgeIteratorT& operator--()
    {
        if (current_ == nullptr)
        {
            if (base_ == nullptr || base_->lastIncident == nullptr)
            {
                throw IteratorException("Декремент итератора инцидентных рёбер в пустом списке");
            }
            current_ = base_->lastIncident;
            return *this;
        }
        if (detail::prevIncidentOf(base_, current_) == nullptr)
        {
            throw IteratorException("Декремент итератора инцидентных рёбер перед началом диапазона");
        }
        current_ = detail::prevIncidentOf(base_, current_);
        return *this;
    }

    IncidentEdgeIteratorT operator--(int)
    {
        IncidentEdgeIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const IncidentEdgeIteratorT& other) const noexcept
    {
        return base_ == other.base_ && current_ == other.current_;
    }

    bool operator!=(const IncidentEdgeIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    IncidentEdgeIteratorT(detail::VertexNode<T>* base, detail::EdgeNode<T>* edge) noexcept
        : base_(base),
          current_(edge)
    {
    }

    void requireValidPosition() const
    {
        if (current_ == nullptr || base_ == nullptr)
        {
            throw IteratorException("Операция с итератором инцидентных рёбер за концом диапазона");
        }
    }

    detail::VertexNode<T>* base_ = nullptr;
    detail::EdgeNode<T>* current_ = nullptr;
};

}
