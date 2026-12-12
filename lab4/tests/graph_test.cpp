#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "graph/Edge.h"
#include "graph/Graph.h"
#include "graph/GraphExceptions.h"

namespace
{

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

TEST(GraphTest, DefaultGraphIsEmpty)
{
    const graph::Graph<int> graph;
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 0u);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddVertexCountsVertices)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    EXPECT_FALSE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 2u);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddVertexRejectsDuplicate)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.addVertex(1), graph::DuplicateVertexException);
    EXPECT_EQ(graph.vertexCount(), 1u);
}

TEST(GraphTest, AddEdgeCountsEdgesBothDirections)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    EXPECT_EQ(graph.edgeCount(), 1u);
    EXPECT_TRUE(graph.containsEdge(1, 2));
    EXPECT_TRUE(graph.containsEdge(2, 1));
}

TEST(GraphTest, AddEdgeRejectsMissingVertex)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.addEdge(1, 2), graph::VertexNotFoundException);
    EXPECT_THROW(graph.addEdge(2, 1), graph::VertexNotFoundException);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddEdgeRejectsDuplicate)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    EXPECT_THROW(graph.addEdge(1, 2), graph::DuplicateEdgeException);
    EXPECT_THROW(graph.addEdge(2, 1), graph::DuplicateEdgeException);
    EXPECT_EQ(graph.edgeCount(), 1u);
}

TEST(GraphTest, AddEdgeRejectsLoop)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.addEdge(1, 1), graph::InvalidDataException);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, ContainsVertexAndEdge)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_TRUE(graph.containsVertex(1));
    EXPECT_FALSE(graph.containsVertex(6));
    EXPECT_TRUE(graph.containsEdge(1, 2));
    EXPECT_TRUE(graph.containsEdge(2, 1));
    EXPECT_FALSE(graph.containsEdge(1, 4));
    EXPECT_FALSE(graph.containsEdge(6, 1));
}

TEST(GraphTest, DegreesOfVertices)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.degree(1), 2u);
    EXPECT_EQ(graph.degree(2), 2u);
    EXPECT_EQ(graph.degree(3), 3u);
    EXPECT_EQ(graph.degree(4), 1u);
    EXPECT_EQ(graph.degree(5), 0u);
}

TEST(GraphTest, DegreeThrowsOnMissingVertex)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.degree(9), graph::VertexNotFoundException);
}

TEST(GraphTest, EdgeDegreeIsTwoForSimpleEdge)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.edgeDegree(1, 2), 2u);
    EXPECT_EQ(graph.edgeDegree(2, 1), 2u);
    EXPECT_THROW(graph.edgeDegree(1, 4), graph::EdgeNotFoundException);
}

TEST(GraphTest, RemoveEdgeKeepsIncidentLists)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.removeEdge(2, 1);
    EXPECT_FALSE(graph.containsEdge(1, 2));
    EXPECT_EQ(graph.edgeCount(), 3u);
    EXPECT_EQ(graph.degree(1), 1u);
    EXPECT_EQ(graph.degree(2), 1u);
    EXPECT_TRUE(graph.containsEdge(2, 3));
}

TEST(GraphTest, RemoveEdgeThrowsWhenMissing)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.removeEdge(1, 4), graph::EdgeNotFoundException);
    EXPECT_THROW(graph.removeEdge(9, 1), graph::VertexNotFoundException);
}

TEST(GraphTest, RemoveVertexRemovesIncidentEdges)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.removeVertex(3);
    EXPECT_FALSE(graph.containsVertex(3));
    EXPECT_EQ(graph.vertexCount(), 4u);
    EXPECT_EQ(graph.edgeCount(), 1u);
    EXPECT_TRUE(graph.containsEdge(1, 2));
    EXPECT_FALSE(graph.containsEdge(2, 3));
    EXPECT_FALSE(graph.containsEdge(3, 4));
    EXPECT_EQ(graph.degree(2), 1u);
    EXPECT_EQ(graph.degree(4), 0u);
}

TEST(GraphTest, RemoveVertexThrowsWhenMissing)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.removeVertex(9), graph::VertexNotFoundException);
}

TEST(GraphTest, CopyConstructorDeepCopies)
{
    const graph::Graph<int> original = makeSampleGraph();
    const graph::Graph<int> copy(original);
    EXPECT_EQ(copy, original);
    EXPECT_EQ(copy.vertexCount(), 5u);
    EXPECT_EQ(copy.edgeCount(), 4u);
}

TEST(GraphTest, CopyIsIndependentFromOriginal)
{
    graph::Graph<int> original = makeSampleGraph();
    const graph::Graph<int> copy(original);
    original.addEdge(4, 5);
    EXPECT_NE(copy, original);
    EXPECT_EQ(copy.edgeCount(), 4u);
    EXPECT_EQ(original.edgeCount(), 5u);
}

TEST(GraphTest, MoveConstructorLeavesSourceEmpty)
{
    graph::Graph<int> source = makeSampleGraph();
    const graph::Graph<int> moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(moved.vertexCount(), 5u);
    EXPECT_EQ(moved.edgeCount(), 4u);
}

TEST(GraphTest, CopyAssignmentReplacesContent)
{
    const graph::Graph<int> source = makeSampleGraph();
    graph::Graph<int> target;
    target.addVertex(100);
    target = source;
    EXPECT_EQ(target, source);
    EXPECT_FALSE(target.containsVertex(100));
}

TEST(GraphTest, CopyAssignmentHandlesSelfAssignment)
{
    graph::Graph<int> graph = makeSampleGraph();
    const graph::Graph<int>& reference = graph;
    const graph::Graph<int> before(graph);
    graph = reference;
    EXPECT_EQ(graph, before);
}

TEST(GraphTest, MoveAssignmentTakesContent)
{
    graph::Graph<int> source = makeSampleGraph();
    graph::Graph<int> target;
    target.addVertex(100);
    target = std::move(source);
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(target.vertexCount(), 5u);
    EXPECT_FALSE(target.containsVertex(100));
}

TEST(GraphTest, SwapExchangesContents)
{
    graph::Graph<int> first = makeSampleGraph();
    graph::Graph<int> second;
    second.addVertex(100);
    first.swap(second);
    EXPECT_EQ(first.vertexCount(), 1u);
    EXPECT_EQ(second.vertexCount(), 5u);
    EXPECT_TRUE(second.containsEdge(1, 2));
}

TEST(GraphTest, ClearRemovesEverything)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.clear();
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.edgeCount(), 0u);
    graph.addVertex(1);
    EXPECT_EQ(graph.vertexCount(), 1u);
}

TEST(GraphTest, EqualGraphsIgnoreInsertionOrder)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);
    graph::Graph<int> second;
    second.addVertex(2);
    second.addVertex(1);
    second.addEdge(2, 1);
    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
}

TEST(GraphTest, DifferentEdgesBreakEquality)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);
    graph::Graph<int> second;
    second.addVertex(1);
    second.addVertex(2);
    second.addEdge(1, 2);
    second.addVertex(3);
    EXPECT_TRUE(first != second);
    EXPECT_FALSE(first == second);
}

TEST(GraphTest, OrderingComparesVerticesFirst)
{
    graph::Graph<int> small;
    small.addVertex(1);
    graph::Graph<int> large;
    large.addVertex(1);
    large.addVertex(2);
    EXPECT_TRUE(small < large);
    EXPECT_TRUE(large > small);
    EXPECT_TRUE(small <= large);
    EXPECT_TRUE(large >= small);
}

TEST(GraphTest, OrderingComparesEdgesWhenVerticesMatch)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);
    graph::Graph<int> second;
    second.addVertex(1);
    second.addVertex(2);
    second.addEdge(1, 2);
    second.addVertex(3);
    second.addEdge(2, 3);
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(second > first);
}

TEST(GraphTest, OrderingGreaterWhenEdgeSetExceeds)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addVertex(3);
    first.addEdge(1, 2);
    first.addEdge(2, 3);
    graph::Graph<int> second;
    second.addVertex(1);
    second.addVertex(2);
    second.addVertex(3);
    second.addEdge(1, 2);
    EXPECT_TRUE(first > second);
    EXPECT_TRUE(second < first);
    EXPECT_FALSE(first < second);
}

TEST(GraphTest, ConstFindEdgeLocatesEdge)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_NE(graph.findEdge(2, 3), graph.cEdgesEnd());
    EXPECT_EQ(*graph.findEdge(3, 2), graph::Edge<int>(2, 3));
}

TEST(GraphTest, PrintUsesIteratorsAndForEach)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    std::ostringstream stream;
    stream << graph;
    EXPECT_NE(stream.str().find("Graph{vertices: [1 2 ]"), std::string::npos);
    EXPECT_NE(stream.str().find("edges: [1 -- 2 ]"), std::string::npos);
}

TEST(GraphTest, WorksWithStringVertices)
{
    graph::Graph<std::string> graph;
    graph.addVertex("минск");
    graph.addVertex("брест");
    graph.addEdge("минск", "брест");
    EXPECT_TRUE(graph.containsEdge("брест", "минск"));
    EXPECT_EQ(graph.degree("минск"), 1u);
    std::size_t vertexCount = 0;
    std::for_each(graph.cVerticesBegin(), graph.cVerticesEnd(),
                  [&vertexCount](const std::string&) { ++vertexCount; });
    EXPECT_EQ(vertexCount, 2u);
}

TEST(GraphTest, ExceptionsFormHierarchy)
{
    graph::Graph<int> graph;
    EXPECT_THROW(
        try { throw graph::DuplicateEdgeException("x"); } catch (const graph::GraphException&) { throw; },
        graph::GraphException);
    try
    {
        graph.removeVertex(9);
        FAIL() << "expected VertexNotFoundException";
    }
    catch (const graph::VertexNotFoundException& error)
    {
        EXPECT_FALSE(std::string(error.what()).empty());
    }
}

TEST(EdgeTest, StoresNormalizedPair)
{
    const graph::Edge<int> edge(5, 3);
    EXPECT_EQ(edge.first(), 3);
    EXPECT_EQ(edge.second(), 5);
}

TEST(EdgeTest, EqualityIgnoresEndpointOrder)
{
    const graph::Edge<int> one(1, 2);
    const graph::Edge<int> same(2, 1);
    const graph::Edge<int> other(1, 3);
    EXPECT_TRUE(one == same);
    EXPECT_TRUE(one != other);
}

TEST(EdgeTest, OrderingIsLexicographic)
{
    const graph::Edge<int> first(1, 5);
    const graph::Edge<int> second(2, 0);
    const graph::Edge<int> third(1, 6);
    EXPECT_TRUE(second < first);
    EXPECT_TRUE(first < third);
    EXPECT_FALSE(third < first);
}

TEST(EdgeTest, PrintsDoubleDashForm)
{
    const graph::Edge<int> edge(1, 2);
    std::ostringstream stream;
    stream << edge;
    EXPECT_EQ(stream.str(), "1 -- 2");
}
