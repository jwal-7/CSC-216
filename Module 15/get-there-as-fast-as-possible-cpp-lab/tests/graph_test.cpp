#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/Graph.hpp"
#include <list>
#include <string>

TEST_CASE("insertNode() and insertEdge()") 
{
    Graph<int> g(false);

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    g.insertEdge(n1, n2, 2, true);

    REQUIRE(g.numNodes() == 2);
    REQUIRE(g.numEdges() == 2); 
}

TEST_CASE("hasEdge") 
{
    Graph<int> g(false); // undirected graph

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    Graph<int>::Node n3(g.insertNode(23));

    g.insertEdge(n1, n2, 2, false);

    REQUIRE(g.numNodes() == 3);
    REQUIRE(g.numEdges() == 2); 
    REQUIRE(g.hasEdge(n1, n2) == true);
    REQUIRE(g.hasEdge(n2, n1) == true);
    REQUIRE(g.hasEdge(n3, n2) == false);
}

TEST_CASE("getEdge") 
{
    Graph<int> g(false); // undirected graph

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    Graph<int>::Edge e{g.insertEdge(n1, n2, 2, false)};

    REQUIRE(g.numNodes() == 2);
    REQUIRE(g.numEdges() == 2); 
    REQUIRE(g.hasEdge(n1, n2) == true);
    REQUIRE(g.hasEdge(n2, n1) == true);
    REQUIRE(e == g.getEdge(n1, n2));
}

TEST_CASE("erase(n)") 
{
    Graph<int> g(false); // undirected graph

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    Graph<int>::Edge e{g.insertEdge(n1, n2, 2, false)};

    REQUIRE(g.numNodes() == 2);
    REQUIRE(g.numEdges() == 2); 

    g.erase(n1);

    REQUIRE(g.numNodes() == 1);
    REQUIRE(g.numEdges() == 0);
}

TEST_CASE("erase(e)") 
{
    Graph<int> g(false); // undirected graph

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    Graph<int>::Edge e{g.insertEdge(n1, n2, 2, false)};

    REQUIRE(g.numNodes() == 2);
    REQUIRE(g.numEdges() == 2); 

    g.erase(e);

    REQUIRE(g.numNodes() == 2);
    REQUIRE(g.numEdges() == 0);
}

TEST_CASE("nodes()") 
{
    Graph<int> g(false); // undirected graph

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    std::list<Graph<int>::Node> allNodes = g.nodes();

    std::string result = "";

    for (const auto& node : allNodes) {
        if (!result.empty()) result += " ";
        result += std::to_string(node.getData());
    }
    
    REQUIRE(result == "18 15");
}



