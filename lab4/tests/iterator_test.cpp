#include <algorithm>
#include <iterator>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include <gtest/gtest.h>

#include "graph/Edge.h"
#include "graph/Graph.h"
#include "graph/GraphExceptions.h"

namespace
{

using graph::Edge;
using graph::Graph;

using IntGraph = graph::Graph<int>;

static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::VertexIterator>::iterator_category,
    std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::VertexIterator>::reference,
    int&>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::ConstVertexIterator>::reference,
    const int&>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::ReverseVertexIterator>::reference,
    int&>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::ConstReverseVertexIterator>::reference,
    const int&>);

static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::EdgeIterator>::iterator_category,
    std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::EdgeIterator>::value_type,
    Edge<int>>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::EdgeIterator>::reference,
    Edge<int>>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::ConstEdgeIterator>::reference,
    Edge<int>>);

static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::IncidentEdgeIterator>::iterator_category,
    std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::AdjacentVertexIterator>::reference,
    int&>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::ConstAdjacentVertexIterator>::reference,
    const int&>);
static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::ConstReverseIncidentEdgeIterator>::reference,
    Edge<int>>);

static_assert(std::is_same_v<
    std::iterator_traits<IntGraph::VertexIterator>::difference_type,
    std::ptrdiff_t>);

static_assert(std::bidirectional_iterator<IntGraph::VertexIterator>);
static_assert(std::bidirectional_iterator<IntGraph::ConstVertexIterator>);
static_assert(std::bidirectional_iterator<IntGraph::EdgeIterator>);
static_assert(std::bidirectional_iterator<IntGraph::IncidentEdgeIterator>);
static_assert(std::bidirectional_iterator<IntGraph::AdjacentVertexIterator>);
static_assert(std::bidirectional_iterator<IntGraph::ReverseVertexIterator>);

graph::Graph<int> makeSampleGraph()
{
    graph::Graph<int> graph;
    for (int value = 1; value <= 5; ++value)
    {
        graph.addVertex(value);
    }
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(1, 3);
    graph.addEdge(3, 4);
    return graph;
}

} // namespace

TEST(VertexIteratorTest, ForwardTraversalFollowsInsertionOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (IntGraph::VertexIterator it = graph.verticesBegin(); it != graph.verticesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST(VertexIteratorTest, ConstIterationOverConstGraph)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (IntGraph::ConstVertexIterator it = graph.cVerticesBegin(); it != graph.cVerticesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST(VertexIteratorTest, DecrementFromEndGivesLastElement)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = graph.verticesEnd();
    --it;
    EXPECT_EQ(*it, 5);
    std::vector<int> values;
    for (; it != graph.verticesBegin(); --it)
    {
        values.push_back(*it);
    }
    values.push_back(*it);
    EXPECT_EQ(values, (std::vector<int>{5, 4, 3, 2, 1}));
}

TEST(VertexIteratorTest, ReverseIterationGivesReversedOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    std::for_each(graph.rVerticesBegin(), graph.rVerticesEnd(),
                  [&values](int value) { values.push_back(value); });
    EXPECT_EQ(values, (std::vector<int>{5, 4, 3, 2, 1}));
}

TEST(VertexIteratorTest, ConstReverseIterationOverConstGraph)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    std::for_each(graph.crVerticesBegin(), graph.crVerticesEnd(),
                  [&values](const int& value) { values.push_back(value); });
    EXPECT_EQ(values, (std::vector<int>{5, 4, 3, 2, 1}));
}

TEST(VertexIteratorTest, PostIncrementAndPostDecrement)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = graph.verticesBegin();
    const IntGraph::VertexIterator previous = it++;
    EXPECT_EQ(*previous, 1);
    EXPECT_EQ(*it, 2);
    const IntGraph::VertexIterator before = it--;
    EXPECT_EQ(*before, 2);
    EXPECT_EQ(*it, 1);
}

TEST(VertexIteratorTest, DefaultIteratorEqualsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    const IntGraph::VertexIterator defaultIterator;
    EXPECT_EQ(defaultIterator, graph.verticesEnd());
    EXPECT_NE(defaultIterator, graph.verticesBegin());
}

TEST(VertexIteratorTest, CopiesCompareEqual)
{
    graph::Graph<int> graph = makeSampleGraph();
    const IntGraph::VertexIterator one = graph.verticesBegin();
    IntGraph::VertexIterator two = one;
    EXPECT_EQ(one, two);
    ++two;
    EXPECT_NE(one, two);
}

TEST(VertexIteratorTest, NonConstIteratorAllowsMutation)
{
    graph::Graph<int> graph = makeSampleGraph();
    *graph.findVertex(1) = 10;
    EXPECT_TRUE(graph.containsVertex(10));
    EXPECT_FALSE(graph.containsVertex(1));
    EXPECT_TRUE(graph.containsEdge(10, 2));
    EXPECT_EQ(graph.degree(10), 2u);
}

TEST(VertexIteratorTest, ArrowOperatorWorks)
{
    graph::Graph<std::string> graph;
    graph.addVertex("alpha");
    graph.addVertex("beta");
    EXPECT_EQ(graph.findVertex("alpha")->length(), 5u);
    EXPECT_EQ(graph.verticesBegin()->length(), 5u);
}

TEST(VertexIteratorTest, DistanceCountsVertices)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(std::distance(graph.verticesBegin(), graph.verticesEnd()), 5);
    EXPECT_EQ(std::distance(graph.rVerticesBegin(), graph.rVerticesEnd()), 5);
}

TEST(EdgeIteratorTest, ForwardTraversalFollowsInsertionOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<Edge<int>> edges;
    for (IntGraph::EdgeIterator it = graph.edgesBegin(); it != graph.edgesEnd(); ++it)
    {
        edges.push_back(*it);
    }
    EXPECT_EQ(edges, (std::vector<Edge<int>>{
        Edge<int>(1, 2), Edge<int>(2, 3), Edge<int>(1, 3), Edge<int>(3, 4)}));
}

TEST(EdgeIteratorTest, ConstIterationOverConstGraph)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::size_t count = 0;
    std::for_each(graph.cEdgesBegin(), graph.cEdgesEnd(),
                  [&count](const Edge<int>&) { ++count; });
    EXPECT_EQ(count, 4u);
}

TEST(EdgeIteratorTest, DecrementFromEndGivesLastEdge)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator it = graph.edgesEnd();
    --it;
    EXPECT_EQ(*it, Edge<int>(3, 4));
    --it;
    EXPECT_EQ(*it, Edge<int>(1, 3));
}

TEST(EdgeIteratorTest, ReverseIterationGivesReversedOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<Edge<int>> edges;
    std::for_each(graph.rEdgesBegin(), graph.rEdgesEnd(),
                  [&edges](const Edge<int>& edge) { edges.push_back(edge); });
    EXPECT_EQ(edges, (std::vector<Edge<int>>{
        Edge<int>(3, 4), Edge<int>(1, 3), Edge<int>(2, 3), Edge<int>(1, 2)}));
}

TEST(EdgeIteratorTest, ConstReverseIterationOverConstGraph)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<Edge<int>> edges;
    std::for_each(graph.crEdgesBegin(), graph.crEdgesEnd(),
                  [&edges](const Edge<int>& edge) { edges.push_back(edge); });
    ASSERT_EQ(edges.size(), 4u);
    EXPECT_EQ(edges.front(), Edge<int>(3, 4));
    EXPECT_EQ(edges.back(), Edge<int>(1, 2));
}

TEST(EdgeIteratorTest, PostIncrementMovesForward)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator it = graph.edgesBegin();
    const IntGraph::EdgeIterator previous = it++;
    EXPECT_EQ(*previous, Edge<int>(1, 2));
    EXPECT_EQ(*it, Edge<int>(2, 3));
}

TEST(EdgeIteratorTest, DereferenceReturnsValueCopy)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator it = graph.edgesBegin();
    Edge<int> edge = *it;
    EXPECT_EQ(edge, Edge<int>(1, 2));
    edge = Edge<int>(7, 8);
    EXPECT_EQ(*it, Edge<int>(1, 2));
    EXPECT_TRUE(graph.containsEdge(1, 2));
}

TEST(FindTest, FindVertexReturnsIteratorToPosition)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = graph.findVertex(3);
    ASSERT_NE(it, graph.verticesEnd());
    std::vector<int> values;
    for (; it != graph.verticesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, (std::vector<int>{3, 4, 5}));
}

TEST(FindTest, FindVertexOfMissingValueReturnsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.findVertex(9), graph.verticesEnd());
    const graph::Graph<int> constGraph = makeSampleGraph();
    EXPECT_EQ(constGraph.findVertex(9), constGraph.cVerticesEnd());
}

TEST(FindTest, FindEdgeReturnsIteratorToEdge)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator it = graph.findEdge(2, 1);
    ASSERT_NE(it, graph.edgesEnd());
    EXPECT_EQ(*it, Edge<int>(1, 2));
    ++it;
    EXPECT_EQ(*it, Edge<int>(2, 3));
}

TEST(FindTest, FindEdgeOfMissingEdgeReturnsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.findEdge(1, 4), graph.edgesEnd());
    EXPECT_EQ(graph.findEdge(4, 1), graph.edgesEnd());
    const graph::Graph<int> constGraph = makeSampleGraph();
    EXPECT_EQ(constGraph.findEdge(1, 5), constGraph.cEdgesEnd());
}

TEST(IncidentEdgeIteratorTest, IteratesEdgesIncidentToVertex)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<Edge<int>> edges;
    for (IntGraph::IncidentEdgeIterator it = graph.incidentEdgesBegin(3);
         it != graph.incidentEdgesEnd(3); ++it)
    {
        edges.push_back(*it);
    }
    EXPECT_EQ(edges, (std::vector<Edge<int>>{
        Edge<int>(2, 3), Edge<int>(1, 3), Edge<int>(3, 4)}));
}

TEST(IncidentEdgeIteratorTest, DecrementFromEndGivesLastIncidentEdge)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::IncidentEdgeIterator it = graph.incidentEdgesEnd(3);
    --it;
    EXPECT_EQ(*it, Edge<int>(3, 4));
    --it;
    --it;
    EXPECT_EQ(*it, Edge<int>(2, 3));
}

TEST(IncidentEdgeIteratorTest, ReverseIterationGivesReversedOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<Edge<int>> edges;
    std::for_each(graph.rIncidentEdgesBegin(3), graph.rIncidentEdgesEnd(3),
                  [&edges](const Edge<int>& edge) { edges.push_back(edge); });
    EXPECT_EQ(edges, (std::vector<Edge<int>>{
        Edge<int>(3, 4), Edge<int>(1, 3), Edge<int>(2, 3)}));
}

TEST(IncidentEdgeIteratorTest, ConstIterationOverConstGraph)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<Edge<int>> edges;
    std::for_each(graph.cIncidentEdgesBegin(3), graph.cIncidentEdgesEnd(3),
                  [&edges](const Edge<int>& edge) { edges.push_back(edge); });
    EXPECT_EQ(edges, (std::vector<Edge<int>>{
        Edge<int>(2, 3), Edge<int>(1, 3), Edge<int>(3, 4)}));
}

TEST(IncidentEdgeIteratorTest, IsolatedVertexRangeIsEmpty)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.incidentEdgesBegin(5), graph.incidentEdgesEnd(5));
    const graph::Graph<int> constGraph = makeSampleGraph();
    EXPECT_EQ(constGraph.cIncidentEdgesBegin(5), constGraph.cIncidentEdgesEnd(5));
}

TEST(IncidentEdgeIteratorTest, IncidentEdgesAfterEdgeRemoval)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.removeEdge(2, 3);
    std::vector<Edge<int>> edges;
    for (IntGraph::IncidentEdgeIterator it = graph.incidentEdgesBegin(3);
         it != graph.incidentEdgesEnd(3); ++it)
    {
        edges.push_back(*it);
    }
    EXPECT_EQ(edges, (std::vector<Edge<int>>{Edge<int>(1, 3), Edge<int>(3, 4)}));
}

TEST(AdjacentVertexIteratorTest, IteratesOtherEndsOfIncidentEdges)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> neighbours;
    for (IntGraph::AdjacentVertexIterator it = graph.adjacentBegin(3);
         it != graph.adjacentEnd(3); ++it)
    {
        neighbours.push_back(*it);
    }
    EXPECT_EQ(neighbours, (std::vector<int>{2, 1, 4}));
}

TEST(AdjacentVertexIteratorTest, DecrementFromEndGivesLastNeighbour)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::AdjacentVertexIterator it = graph.adjacentEnd(1);
    --it;
    EXPECT_EQ(*it, 3);
    --it;
    EXPECT_EQ(*it, 2);
}

TEST(AdjacentVertexIteratorTest, ReverseIterationGivesReversedOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> neighbours;
    std::for_each(graph.rAdjacentBegin(3), graph.rAdjacentEnd(3),
                  [&neighbours](int value) { neighbours.push_back(value); });
    EXPECT_EQ(neighbours, (std::vector<int>{4, 1, 2}));
}

TEST(AdjacentVertexIteratorTest, ConstReverseIterationOverConstGraph)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> neighbours;
    std::for_each(graph.crAdjacentBegin(1), graph.crAdjacentEnd(1),
                  [&neighbours](const int& value) { neighbours.push_back(value); });
    EXPECT_EQ(neighbours, (std::vector<int>{3, 2}));
}

TEST(AdjacentVertexIteratorTest, IsolatedVertexHasNoNeighbours)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.adjacentBegin(5), graph.adjacentEnd(5));
}

TEST(AdjacentVertexIteratorTest, ArrowOperatorWorks)
{
    graph::Graph<std::string> graph;
    graph.addVertex("alpha");
    graph.addVertex("beta");
    graph.addEdge("alpha", "beta");
    const IntGraph::size_type length = graph.adjacentBegin("alpha")->length();
    EXPECT_EQ(length, 4u);
}

TEST(EraseTest, EraseVertexReturnsFollowingIterator)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator following = graph.eraseVertex(graph.findVertex(2));
    EXPECT_EQ(*following, 3);
    EXPECT_EQ(graph.vertexCount(), 4u);
    EXPECT_EQ(graph.edgeCount(), 2u);
}

TEST(EraseTest, EraseLastVertexReturnsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator following = graph.eraseVertex(graph.findVertex(5));
    EXPECT_EQ(following, graph.verticesEnd());
    EXPECT_EQ(graph.vertexCount(), 4u);
}

TEST(EraseTest, EraseEdgeReturnsFollowingIterator)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator following = graph.eraseEdge(graph.findEdge(1, 2));
    EXPECT_EQ(*following, Edge<int>(2, 3));
    EXPECT_EQ(graph.edgeCount(), 3u);
}

TEST(EraseTest, EraseLastEdgeReturnsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator following = graph.eraseEdge(graph.findEdge(3, 4));
    EXPECT_EQ(following, graph.edgesEnd());
    EXPECT_EQ(graph.edgeCount(), 3u);
}

TEST(EraseTest, EraseEndIteratorThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.eraseVertex(graph.verticesEnd()), graph::IteratorException);
    EXPECT_THROW(graph.eraseEdge(graph.edgesEnd()), graph::IteratorException);
}

TEST(EraseTest, EraseAllVerticesByLoop)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = graph.verticesBegin();
    while (it != graph.verticesEnd())
    {
        it = graph.eraseVertex(it);
    }
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(EraseTest, EraseAllEdgesByLoop)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator it = graph.edgesBegin();
    while (it != graph.edgesEnd())
    {
        it = graph.eraseEdge(it);
    }
    EXPECT_EQ(graph.edgeCount(), 0u);
    EXPECT_EQ(graph.vertexCount(), 5u);
    EXPECT_EQ(graph.degree(3), 0u);
}

TEST(IteratorExceptionTest, DereferencingVertexEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(*graph.verticesEnd(), graph::IteratorException);
}

TEST(IteratorExceptionTest, IncrementingVertexEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = graph.verticesEnd();
    EXPECT_THROW(++it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingVertexBeginThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = graph.verticesBegin();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingVertexEndOfEmptyGraphThrows)
{
    graph::Graph<int> graph;
    IntGraph::VertexIterator it = graph.verticesEnd();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DereferencingEdgeEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(*graph.edgesEnd(), graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingEdgeEndOfGraphWithoutEdgesThrows)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    IntGraph::EdgeIterator it = graph.edgesEnd();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingEdgeBeginThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::EdgeIterator it = graph.edgesBegin();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingIncidentEndOfIsolatedVertexThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::IncidentEdgeIterator it = graph.incidentEdgesEnd(5);
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingAdjacentEndOfIsolatedVertexThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::AdjacentVertexIterator it = graph.adjacentEnd(5);
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DereferencingIncidentEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(*graph.incidentEdgesEnd(3), graph::IteratorException);
}

TEST(IteratorExceptionTest, IncrementingIncidentEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::IncidentEdgeIterator it = graph.incidentEdgesEnd(3);
    EXPECT_THROW(++it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingIncidentBeginThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::IncidentEdgeIterator it = graph.incidentEdgesBegin(3);
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(IteratorExceptionTest, DereferencingAdjacentEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(*graph.adjacentEnd(3), graph::IteratorException);
}

TEST(IteratorExceptionTest, DecrementingAdjacentBeginThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::AdjacentVertexIterator it = graph.adjacentBegin(3);
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(GenericAlgorithmTest, ForEachCollectsVertices)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    std::for_each(graph.verticesBegin(), graph.verticesEnd(),
                  [&values](int value) { values.push_back(value); });
    EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST(GenericAlgorithmTest, CountIfFiltersAdjacentVertices)
{
    graph::Graph<int> graph = makeSampleGraph();
    const std::size_t greater = std::count_if(
        graph.adjacentBegin(3), graph.adjacentEnd(3), [](int value) { return value > 2; });
    EXPECT_EQ(greater, 1u);
    const std::size_t all = std::count_if(
        graph.adjacentBegin(3), graph.adjacentEnd(3), [](int) { return true; });
    EXPECT_EQ(all, 3u);
}

TEST(GenericAlgorithmTest, DistanceMatchesDegree)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(static_cast<std::size_t>(
                  std::distance(graph.incidentEdgesBegin(3), graph.incidentEdgesEnd(3))),
              graph.degree(3));
    EXPECT_EQ(static_cast<std::size_t>(
                  std::distance(graph.adjacentBegin(3), graph.adjacentEnd(3))),
              graph.degree(3));
    EXPECT_EQ(static_cast<std::size_t>(
                  std::distance(graph.edgesBegin(), graph.edgesEnd())),
              graph.edgeCount());
}

TEST(GenericAlgorithmTest, FindIfLocatesVertex)
{
    graph::Graph<int> graph = makeSampleGraph();
    IntGraph::VertexIterator it = std::find_if(
        graph.verticesBegin(), graph.verticesEnd(), [](int value) { return value >= 4; });
    ASSERT_NE(it, graph.verticesEnd());
    EXPECT_EQ(*it, 4);
}
