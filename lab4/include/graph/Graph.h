#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ostream>
#include <utility>
#include <vector>

#include "graph/AdjacentVertexIterator.h"
#include "graph/Edge.h"
#include "graph/EdgeIterator.h"
#include "graph/GraphExceptions.h"
#include "graph/GraphNodes.h"
#include "graph/IncidentEdgeIterator.h"
#include "graph/VertexIterator.h"

namespace graph
{

/**
 * @brief Неориентированный граф — обобщённый контейнер (ортогональный список смежности).
 *
 * Представление — ортогональный список смежности: список вершин и список
 * рёбер двусвязные, каждый узел ребра включён сразу в два списка
 * инцидентности своих вершин через перекрёстные пары связей. Внутреннее
 * представление наружу не раскрывается — только методы и итераторы.
 * Петли запрещены, кратные рёбра запрещены.
 *
 * Для каждой группы обхода предоставляются обычная, константная,
 * reverse- и константная reverse-модификация итератора; reverse
 * строится обобщённым адаптером std::reverse_iterator. Двусвязность
 * списков даёт инкремент и декремент за O(1).
 *
 * @tparam T Тип значения вершины. Требуются конструктор по умолчанию,
 *         operator== (проверки присутствия) и operator< (упорядочение
 *         при сравнении графов); для печати — operator<<.
 */
template <typename T>
class Graph
{
public:
    /** @brief Тип хранимого значения вершины. */
    using value_type = T;

    /** @brief Тип количественных характеристик графа. */
    using size_type = std::size_t;

    using VertexIterator = VertexIteratorT<T>;
    using ConstVertexIterator = VertexIteratorT<T, true>;
    using ReverseVertexIterator = std::reverse_iterator<VertexIterator>;
    using ConstReverseVertexIterator = std::reverse_iterator<ConstVertexIterator>;

    using EdgeIterator = EdgeIteratorT<T>;
    using ConstEdgeIterator = EdgeIteratorT<T, true>;
    using ReverseEdgeIterator = std::reverse_iterator<EdgeIterator>;
    using ConstReverseEdgeIterator = std::reverse_iterator<ConstEdgeIterator>;

    using IncidentEdgeIterator = IncidentEdgeIteratorT<T>;
    using ConstIncidentEdgeIterator = IncidentEdgeIteratorT<T, true>;
    using ReverseIncidentEdgeIterator = std::reverse_iterator<IncidentEdgeIterator>;
    using ConstReverseIncidentEdgeIterator = std::reverse_iterator<ConstIncidentEdgeIterator>;

    using AdjacentVertexIterator = AdjacentVertexIteratorT<T>;
    using ConstAdjacentVertexIterator = AdjacentVertexIteratorT<T, true>;
    using ReverseAdjacentVertexIterator = std::reverse_iterator<AdjacentVertexIterator>;
    using ConstReverseAdjacentVertexIterator = std::reverse_iterator<ConstAdjacentVertexIterator>;

    /** @brief Создаёт пустой граф. */
    Graph() noexcept = default;

    /** @brief Глубокая копия: порядок вершин и рёбер сохраняется. */
    Graph(const Graph& other)
        : Graph()
    {
        for (ConstVertexIterator it = other.cVerticesBegin(); it != other.cVerticesEnd(); ++it)
        {
            addVertex(*it);
        }
        for (ConstEdgeIterator it = other.cEdgesBegin(); it != other.cEdgesEnd(); ++it)
        {
            const Edge<T> edge = *it;
            addEdge(edge.first(), edge.second());
        }
    }

    /** @brief Перенос представления; граф-источник остаётся пустым. */
    Graph(Graph&& other) noexcept
        : firstVertex_(other.firstVertex_),
          lastVertex_(other.lastVertex_),
          firstEdge_(other.firstEdge_),
          lastEdge_(other.lastEdge_),
          vertexCount_(other.vertexCount_),
          edgeCount_(other.edgeCount_)
    {
        other.firstVertex_ = nullptr;
        other.lastVertex_ = nullptr;
        other.firstEdge_ = nullptr;
        other.lastEdge_ = nullptr;
        other.vertexCount_ = 0;
        other.edgeCount_ = 0;
    }

    /** @brief Освобождает все вершины и рёбра. */
    ~Graph()
    {
        destroyNodes();
    }

    /** @brief Присваивание копированием (copy-and-swap). */
    Graph& operator=(const Graph& other)
    {
        Graph temporary(other);
        swap(temporary);
        return *this;
    }

    /** @brief Присваивание переносом; источник остаётся пустым. */
    Graph& operator=(Graph&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            firstVertex_ = other.firstVertex_;
            lastVertex_ = other.lastVertex_;
            firstEdge_ = other.firstEdge_;
            lastEdge_ = other.lastEdge_;
            vertexCount_ = other.vertexCount_;
            edgeCount_ = other.edgeCount_;
            other.firstVertex_ = nullptr;
            other.lastVertex_ = nullptr;
            other.firstEdge_ = nullptr;
            other.lastEdge_ = nullptr;
            other.vertexCount_ = 0;
            other.edgeCount_ = 0;
        }
        return *this;
    }

    /** @brief Обмен внутренним представлением двух графов. */
    void swap(Graph& other) noexcept
    {
        std::swap(firstVertex_, other.firstVertex_);
        std::swap(lastVertex_, other.lastVertex_);
        std::swap(firstEdge_, other.firstEdge_);
        std::swap(lastEdge_, other.lastEdge_);
        std::swap(vertexCount_, other.vertexCount_);
        std::swap(edgeCount_, other.edgeCount_);
    }

    /** @return true, если граф пуст (нет ни одной вершины). */
    bool empty() const noexcept
    {
        return vertexCount_ == 0;
    }

    /** @brief Удаляет все вершины и рёбра. */
    void clear() noexcept
    {
        destroyNodes();
    }

    /** @return true, если вершина с таким значением есть. */
    bool containsVertex(const T& value) const
    {
        return findNode(value) != nullptr;
    }

    /** @return true, если ребро между значениями есть. */
    bool containsEdge(const T& one, const T& other) const
    {
        return findEdgeNode(one, other) != nullptr;
    }

    /** @return Число вершин. */
    size_type vertexCount() const noexcept
    {
        return vertexCount_;
    }

    /** @return Число рёбер. */
    size_type edgeCount() const noexcept
    {
        return edgeCount_;
    }

    /**
     * @brief Число рёбер, инцидентных вершине.
     * @throws VertexNotFoundException Если вершины нет.
     */
    size_type degree(const T& value) const
    {
        return requireNode(value)->degree;
    }

    /**
     * @brief Степень ребра — число вершин на его концах.
     *
     * Петли в графе запрещены, поэтому степень любого ребра равна 2.
     * @throws EdgeNotFoundException Если ребра нет.
     */
    size_type edgeDegree(const T& one, const T& other) const
    {
        if (findEdgeNode(one, other) == nullptr)
        {
            throw EdgeNotFoundException("Ребро отсутствует в графе");
        }
        return 2;
    }

    /** @return Итератор на вершину; конец — если вершины нет. */
    VertexIterator findVertex(const T& value)
    {
        return VertexIterator(firstVertex_, lastVertex_, findNode(value));
    }

    /** @return Константный итератор на вершину; конец — если вершины нет. */
    ConstVertexIterator findVertex(const T& value) const
    {
        return ConstVertexIterator(firstVertex_, lastVertex_, findNode(value));
    }

    /** @return Итератор на ребро; конец — если ребра нет. */
    EdgeIterator findEdge(const T& one, const T& other)
    {
        detail::EdgeNode<T>* node = findEdgeNode(one, other);
        if (node == nullptr)
        {
            return edgesEnd();
        }
        return EdgeIterator(firstEdge_, lastEdge_, node);
    }

    /** @return Константный итератор на ребро; конец — если ребра нет. */
    ConstEdgeIterator findEdge(const T& one, const T& other) const
    {
        detail::EdgeNode<T>* node = findEdgeNode(one, other);
        if (node == nullptr)
        {
            return cEdgesEnd();
        }
        return ConstEdgeIterator(firstEdge_, lastEdge_, node);
    }

    /**
     * @brief Добавляет вершину в конец списка вершин.
     * @throws DuplicateVertexException Если вершина уже есть.
     */
    void addVertex(const T& value)
    {
        if (containsVertex(value))
        {
            throw DuplicateVertexException("Вершина уже есть в графе");
        }
        auto* node = new detail::VertexNode<T>{};
        node->value = value;
        if (firstVertex_ == nullptr)
        {
            firstVertex_ = node;
            lastVertex_ = node;
        }
        else
        {
            node->prev = lastVertex_;
            lastVertex_->next = node;
            lastVertex_ = node;
        }
        vertexCount_ += 1;
    }

    /**
     * @brief Добавляет ребро между вершинами.
     *
     * Узел ребра включается в хвосты списков инцидентности обеих вершин:
     * в список вершины one — парой first-связей, в список вершины
     * other — парой second-связей.
     * @throws InvalidDataException Если значения совпадают (петля).
     * @throws VertexNotFoundException Если одной из вершин нет.
     * @throws DuplicateEdgeException Если ребро уже есть.
     */
    void addEdge(const T& one, const T& other)
    {
        if (one == other)
        {
            throw InvalidDataException("Петли в неориентированном графе запрещены");
        }
        detail::VertexNode<T>* first = requireNode(one);
        detail::VertexNode<T>* second = requireNode(other);
        if (findEdgeNode(one, other) != nullptr)
        {
            throw DuplicateEdgeException("Ребро уже есть в графе");
        }
        auto* node = new detail::EdgeNode<T>{};
        node->first = first;
        node->second = second;
        appendToIncidentList(first, node, true);
        appendToIncidentList(second, node, false);
        appendToEdgeList(node);
        first->degree += 1;
        second->degree += 1;
        edgeCount_ += 1;
    }

    /**
     * @brief Удаляет вершину и все инцидентные ей рёбра.
     * @throws VertexNotFoundException Если вершины нет.
     */
    void removeVertex(const T& value)
    {
        detail::VertexNode<T>* node = requireNode(value);
        while (node->firstIncident != nullptr)
        {
            removeEdgeNode(node->firstIncident);
        }
        if (node->prev != nullptr)
        {
            node->prev->next = node->next;
        }
        else
        {
            firstVertex_ = node->next;
        }
        if (node->next != nullptr)
        {
            node->next->prev = node->prev;
        }
        else
        {
            lastVertex_ = node->prev;
        }
        vertexCount_ -= 1;
        delete node;
    }

    /**
     * @brief Удаляет ребро между вершинами.
     * @throws VertexNotFoundException Если одной из вершин нет.
     * @throws EdgeNotFoundException Если ребра нет.
     */
    void removeEdge(const T& one, const T& other)
    {
        detail::EdgeNode<T>* node = findEdgeNode(one, other);
        if (node == nullptr)
        {
            requireNode(one);
            requireNode(other);
            throw EdgeNotFoundException("Ребро отсутствует в графе");
        }
        removeEdgeNode(node);
    }

    /**
     * @brief Удаляет вершину по итератору на неё.
     * @return Итератор на вершину, следующую за удалённой.
     * @throws IteratorException Если итератор за концом диапазона.
     */
    VertexIterator eraseVertex(const VertexIterator& position)
    {
        detail::VertexNode<T>* node = position.current_;
        if (node == nullptr)
        {
            throw IteratorException("Удаление по итератору за концом диапазона");
        }
        detail::VertexNode<T>* following = node->next;
        removeVertex(node->value);
        return VertexIterator(firstVertex_, lastVertex_, following);
    }

    /**
     * @brief Удаляет ребро по итератору на него.
     * @return Итератор на ребро, следующее за удалённым.
     * @throws IteratorException Если итератор за концом диапазона.
     */
    EdgeIterator eraseEdge(const EdgeIterator& position)
    {
        detail::EdgeNode<T>* node = position.current_;
        if (node == nullptr)
        {
            throw IteratorException("Удаление по итератору за концом диапазона");
        }
        detail::EdgeNode<T>* following = node->nextAll;
        removeEdgeNode(node);
        return EdgeIterator(firstEdge_, lastEdge_, following);
    }

    // — итераторы по вершинам —

    VertexIterator verticesBegin()
    {
        return VertexIterator(firstVertex_, lastVertex_, firstVertex_);
    }

    VertexIterator verticesEnd()
    {
        return VertexIterator(firstVertex_, lastVertex_, nullptr);
    }

    ConstVertexIterator cVerticesBegin() const
    {
        return ConstVertexIterator(firstVertex_, lastVertex_, firstVertex_);
    }

    ConstVertexIterator cVerticesEnd() const
    {
        return ConstVertexIterator(firstVertex_, lastVertex_, nullptr);
    }

    ReverseVertexIterator rVerticesBegin()
    {
        return ReverseVertexIterator(verticesEnd());
    }

    ReverseVertexIterator rVerticesEnd()
    {
        return ReverseVertexIterator(verticesBegin());
    }

    ConstReverseVertexIterator crVerticesBegin() const
    {
        return ConstReverseVertexIterator(cVerticesEnd());
    }

    ConstReverseVertexIterator crVerticesEnd() const
    {
        return ConstReverseVertexIterator(cVerticesBegin());
    }

    // — итераторы по всем рёбрам —

    EdgeIterator edgesBegin()
    {
        return EdgeIterator(firstEdge_, lastEdge_, firstEdge_);
    }

    EdgeIterator edgesEnd()
    {
        return EdgeIterator(firstEdge_, lastEdge_, nullptr);
    }

    ConstEdgeIterator cEdgesBegin() const
    {
        return ConstEdgeIterator(firstEdge_, lastEdge_, firstEdge_);
    }

    ConstEdgeIterator cEdgesEnd() const
    {
        return ConstEdgeIterator(firstEdge_, lastEdge_, nullptr);
    }

    ReverseEdgeIterator rEdgesBegin()
    {
        return ReverseEdgeIterator(edgesEnd());
    }

    ReverseEdgeIterator rEdgesEnd()
    {
        return ReverseEdgeIterator(edgesBegin());
    }

    ConstReverseEdgeIterator crEdgesBegin() const
    {
        return ConstReverseEdgeIterator(cEdgesEnd());
    }

    ConstReverseEdgeIterator crEdgesEnd() const
    {
        return ConstReverseEdgeIterator(cEdgesBegin());
    }

    // — итераторы по рёбрам, инцидентным вершине —

    /**
     * @brief Итератор начала списка инцидентных рёбер.
     * @throws VertexNotFoundException Если вершины нет.
     */
    IncidentEdgeIterator incidentEdgesBegin(const T& value)
    {
        detail::VertexNode<T>* node = requireNode(value);
        return IncidentEdgeIterator(node, node->firstIncident);
    }

    /**
     * @brief Итератор конца диапазона инцидентных рёбер.
     * @throws VertexNotFoundException Если вершины нет.
     */
    IncidentEdgeIterator incidentEdgesEnd(const T& value)
    {
        return IncidentEdgeIterator(requireNode(value), nullptr);
    }

    ConstIncidentEdgeIterator cIncidentEdgesBegin(const T& value) const
    {
        detail::VertexNode<T>* node = requireNode(value);
        return ConstIncidentEdgeIterator(node, node->firstIncident);
    }

    ConstIncidentEdgeIterator cIncidentEdgesEnd(const T& value) const
    {
        return ConstIncidentEdgeIterator(requireNode(value), nullptr);
    }

    ReverseIncidentEdgeIterator rIncidentEdgesBegin(const T& value)
    {
        return ReverseIncidentEdgeIterator(incidentEdgesEnd(value));
    }

    ReverseIncidentEdgeIterator rIncidentEdgesEnd(const T& value)
    {
        return ReverseIncidentEdgeIterator(incidentEdgesBegin(value));
    }

    ConstReverseIncidentEdgeIterator crIncidentEdgesBegin(const T& value) const
    {
        return ConstReverseIncidentEdgeIterator(cIncidentEdgesEnd(value));
    }

    ConstReverseIncidentEdgeIterator crIncidentEdgesEnd(const T& value) const
    {
        return ConstReverseIncidentEdgeIterator(cIncidentEdgesBegin(value));
    }

    // — итераторы по вершинам, смежным данной —

    /**
     * @brief Итератор начала списка смежных вершин.
     * @throws VertexNotFoundException Если вершины нет.
     */
    AdjacentVertexIterator adjacentBegin(const T& value)
    {
        detail::VertexNode<T>* node = requireNode(value);
        return AdjacentVertexIterator(node, node->firstIncident);
    }

    /**
     * @brief Итератор конца диапазона смежных вершин.
     * @throws VertexNotFoundException Если вершины нет.
     */
    AdjacentVertexIterator adjacentEnd(const T& value)
    {
        return AdjacentVertexIterator(requireNode(value), nullptr);
    }

    ConstAdjacentVertexIterator cAdjacentBegin(const T& value) const
    {
        detail::VertexNode<T>* node = requireNode(value);
        return ConstAdjacentVertexIterator(node, node->firstIncident);
    }

    ConstAdjacentVertexIterator cAdjacentEnd(const T& value) const
    {
        return ConstAdjacentVertexIterator(requireNode(value), nullptr);
    }

    ReverseAdjacentVertexIterator rAdjacentBegin(const T& value)
    {
        return ReverseAdjacentVertexIterator(adjacentEnd(value));
    }

    ReverseAdjacentVertexIterator rAdjacentEnd(const T& value)
    {
        return ReverseAdjacentVertexIterator(adjacentBegin(value));
    }

    ConstReverseAdjacentVertexIterator crAdjacentBegin(const T& value) const
    {
        return ConstReverseAdjacentVertexIterator(cAdjacentEnd(value));
    }

    ConstReverseAdjacentVertexIterator crAdjacentEnd(const T& value) const
    {
        return ConstReverseAdjacentVertexIterator(cAdjacentBegin(value));
    }

    // — сравнение графов —

    /** @brief Равенство: совпадают множества вершин и рёбер. */
    bool operator==(const Graph& other) const
    {
        return compareWith(other) == 0;
    }

    bool operator!=(const Graph& other) const
    {
        return compareWith(other) != 0;
    }

    /** @brief Лексикографический порядок: вершины, затем рёбра (отсортированные). */
    bool operator<(const Graph& other) const
    {
        return compareWith(other) < 0;
    }

    bool operator>(const Graph& other) const
    {
        return compareWith(other) > 0;
    }

    bool operator<=(const Graph& other) const
    {
        return compareWith(other) <= 0;
    }

    bool operator>=(const Graph& other) const
    {
        return compareWith(other) >= 0;
    }

private:
    detail::VertexNode<T>* findNode(const T& value) const
    {
        for (detail::VertexNode<T>* node = firstVertex_; node != nullptr; node = node->next)
        {
            if (node->value == value)
            {
                return node;
            }
        }
        return nullptr;
    }

    detail::VertexNode<T>* requireNode(const T& value) const
    {
        detail::VertexNode<T>* node = findNode(value);
        if (node == nullptr)
        {
            throw VertexNotFoundException("Вершина отсутствует в графе");
        }
        return node;
    }

    detail::EdgeNode<T>* findEdgeNode(const T& one, const T& other) const
    {
        detail::VertexNode<T>* node = findNode(one);
        if (node == nullptr)
        {
            return nullptr;
        }
        for (detail::EdgeNode<T>* edge = node->firstIncident; edge != nullptr;
             edge = detail::nextIncidentOf(node, edge))
        {
            if (detail::otherEndOf(node, edge)->value == other)
            {
                return edge;
            }
        }
        return nullptr;
    }

    static void appendToIncidentList(detail::VertexNode<T>* vertex, detail::EdgeNode<T>* node,
                                     bool asFirst)
    {
        detail::EdgeNode<T>* tail = vertex->lastIncident;
        if (tail == nullptr)
        {
            vertex->firstIncident = node;
            vertex->lastIncident = node;
            return;
        }
        if (tail->first == vertex)
        {
            tail->nextFirst = node;
        }
        else
        {
            tail->nextSecond = node;
        }
        if (asFirst)
        {
            node->prevFirst = tail;
        }
        else
        {
            node->prevSecond = tail;
        }
        vertex->lastIncident = node;
    }

    void appendToEdgeList(detail::EdgeNode<T>* node)
    {
        if (lastEdge_ == nullptr)
        {
            firstEdge_ = node;
            lastEdge_ = node;
            return;
        }
        node->prevAll = lastEdge_;
        lastEdge_->nextAll = node;
        lastEdge_ = node;
    }

    void removeEdgeNode(detail::EdgeNode<T>* node)
    {
        unlinkFromIncident(node, node->first);
        unlinkFromIncident(node, node->second);
        if (firstEdge_ == node)
        {
            firstEdge_ = node->nextAll;
        }
        if (lastEdge_ == node)
        {
            lastEdge_ = node->prevAll;
        }
        if (node->prevAll != nullptr)
        {
            node->prevAll->nextAll = node->nextAll;
        }
        if (node->nextAll != nullptr)
        {
            node->nextAll->prevAll = node->prevAll;
        }
        node->first->degree -= 1;
        node->second->degree -= 1;
        edgeCount_ -= 1;
        delete node;
    }

    static void unlinkFromIncident(detail::EdgeNode<T>* node, detail::VertexNode<T>* vertex)
    {
        detail::EdgeNode<T>* previous = detail::prevIncidentOf(vertex, node);
        detail::EdgeNode<T>* next = detail::nextIncidentOf(vertex, node);
        if (previous != nullptr)
        {
            if (previous->first == vertex)
            {
                previous->nextFirst = next;
            }
            else
            {
                previous->nextSecond = next;
            }
        }
        if (next != nullptr)
        {
            if (next->first == vertex)
            {
                next->prevFirst = previous;
            }
            else
            {
                next->prevSecond = previous;
            }
        }
        if (vertex->firstIncident == node)
        {
            vertex->firstIncident = next;
        }
        if (vertex->lastIncident == node)
        {
            vertex->lastIncident = previous;
        }
    }

    void destroyNodes() noexcept
    {
        detail::EdgeNode<T>* edge = firstEdge_;
        while (edge != nullptr)
        {
            detail::EdgeNode<T>* nextEdge = edge->nextAll;
            delete edge;
            edge = nextEdge;
        }
        detail::VertexNode<T>* vertex = firstVertex_;
        while (vertex != nullptr)
        {
            detail::VertexNode<T>* nextVertex = vertex->next;
            delete vertex;
            vertex = nextVertex;
        }
        firstVertex_ = nullptr;
        lastVertex_ = nullptr;
        firstEdge_ = nullptr;
        lastEdge_ = nullptr;
        vertexCount_ = 0;
        edgeCount_ = 0;
    }

    std::vector<T> sortedVertexValues() const
    {
        std::vector<T> values;
        values.reserve(vertexCount_);
        for (ConstVertexIterator it = cVerticesBegin(); it != cVerticesEnd(); ++it)
        {
            values.push_back(*it);
        }
        std::sort(values.begin(), values.end());
        return values;
    }

    std::vector<Edge<T>> sortedEdgeValues() const
    {
        std::vector<Edge<T>> values;
        values.reserve(edgeCount_);
        for (ConstEdgeIterator it = cEdgesBegin(); it != cEdgesEnd(); ++it)
        {
            values.push_back(*it);
        }
        std::sort(values.begin(), values.end());
        return values;
    }

    int compareWith(const Graph& other) const
    {
        const std::vector<T> myVertices = sortedVertexValues();
        const std::vector<T> otherVertices = other.sortedVertexValues();
        if (myVertices < otherVertices)
        {
            return -1;
        }
        if (otherVertices < myVertices)
        {
            return 1;
        }
        const std::vector<Edge<T>> myEdges = sortedEdgeValues();
        const std::vector<Edge<T>> otherEdges = other.sortedEdgeValues();
        if (myEdges < otherEdges)
        {
            return -1;
        }
        if (otherEdges < myEdges)
        {
            return 1;
        }
        return 0;
    }

    detail::VertexNode<T>* firstVertex_ = nullptr;
    detail::VertexNode<T>* lastVertex_ = nullptr;
    detail::EdgeNode<T>* firstEdge_ = nullptr;
    detail::EdgeNode<T>* lastEdge_ = nullptr;
    size_type vertexCount_ = 0;
    size_type edgeCount_ = 0;
};

/**
 * @brief Печатает граф через итераторы и обобщённый алгоритм std::for_each.
 *
 * Требуется operator<< для типа T.
 */
template <typename T>
std::ostream& operator<<(std::ostream& os, const Graph<T>& graph)
{
    os << "Graph{vertices: [";
    std::for_each(graph.cVerticesBegin(), graph.cVerticesEnd(),
                  [&os](const T& value) { os << value << ' '; });
    os << "]; edges: [";
    std::for_each(graph.cEdgesBegin(), graph.cEdgesEnd(),
                  [&os](const Edge<T>& edge) { os << edge << ' '; });
    os << "]}";
    return os;
}

}
