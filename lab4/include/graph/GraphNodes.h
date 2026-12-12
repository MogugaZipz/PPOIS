#pragma once

namespace graph
{

namespace detail
{

template <typename T>
struct EdgeNode;

/**
 * @brief Узел списка вершин графа.
 *
 * Вершина хранит значение, голову и хвост своего списка инцидентных
 * рёбер, степень и связи двусвязного списка вершин.
 */
template <typename T>
struct VertexNode
{
    /** @brief Значение, хранимое в вершине. */
    T value{};

    /** @brief Голова списка инцидентных рёбер; nullptr, если рёбер нет. */
    EdgeNode<T>* firstIncident = nullptr;

    /** @brief Хвост списка инцидентных рёбер; nullptr, если рёбер нет. */
    EdgeNode<T>* lastIncident = nullptr;

    /** @brief Следующая вершина графа. */
    VertexNode* next = nullptr;

    /** @brief Предыдущая вершина графа. */
    VertexNode* prev = nullptr;

    /** @brief Степень вершины. */
    std::size_t degree = 0;
};

/**
 * @brief Узел ребра ортогонального списка смежности.
 *
 * Один узел ребра включён сразу в два двусвязных списка вершин: через
 * пару first-связей — в список вершины first, через пару second-связей —
 * в список вершины second. Дополнительно ребро входит в сквозной
 * двусвязный список всех рёбер графа.
 */
template <typename T>
struct EdgeNode
{
    /** @brief Первый конец ребра. */
    VertexNode<T>* first = nullptr;

    /** @brief Второй конец ребра. */
    VertexNode<T>* second = nullptr;

    /** @brief Следующее ребро в списке вершины first. */
    EdgeNode* nextFirst = nullptr;

    /** @brief Предыдущее ребро в списке вершины first. */
    EdgeNode* prevFirst = nullptr;

    /** @brief Следующее ребро в списке вершины second. */
    EdgeNode* nextSecond = nullptr;

    /** @brief Предыдущее ребро в списке вершины second. */
    EdgeNode* prevSecond = nullptr;

    /** @brief Следующее ребро сквозного списка рёбер. */
    EdgeNode* nextAll = nullptr;

    /** @brief Предыдущее ребро сквозного списка рёбер. */
    EdgeNode* prevAll = nullptr;
};

/**
 * @brief Переход к следующему ребру в списке вершины.
 * @param vertex Вершина-владелец списка.
 * @param edge Текущее ребро.
 * @return Следующее ребро или nullptr.
 */
template <typename T>
EdgeNode<T>* nextIncidentOf(VertexNode<T>* vertex, EdgeNode<T>* edge)
{
    return edge->first == vertex ? edge->nextFirst : edge->nextSecond;
}

/**
 * @brief Переход к предыдущему ребру в списке вершины.
 * @param vertex Вершина-владелец списка.
 * @param edge Текущее ребро.
 * @return Предыдущее ребро или nullptr.
 */
template <typename T>
EdgeNode<T>* prevIncidentOf(VertexNode<T>* vertex, EdgeNode<T>* edge)
{
    return edge->first == vertex ? edge->prevFirst : edge->prevSecond;
}

/**
 * @brief Второй конец ребра относительно вершины.
 * @param vertex Один конец ребра.
 * @param edge Ребро.
 * @return Противоположная вершина.
 */
template <typename T>
VertexNode<T>* otherEndOf(VertexNode<T>* vertex, EdgeNode<T>* edge)
{
    return edge->first == vertex ? edge->second : edge->first;
}

}

}
