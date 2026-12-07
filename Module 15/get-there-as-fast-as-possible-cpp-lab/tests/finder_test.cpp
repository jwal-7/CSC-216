#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/Graph.hpp"
#include "../src/Finder.hpp"
#include <cstdlib>

TEST_CASE("sample graph 1") 
{
    Finder f;
    Graph<int> g(false);

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    g.insertEdge(n1, n2, 2, false);

    REQUIRE(f.findShortest(g, n1, n2) == 2);
}

TEST_CASE("start == end")
{
    Finder f;
    Graph<int> g(false);

    Graph<int>::Node n1(g.insertNode(15));

    REQUIRE(f.findShortest(g, n1, n1) == 0);
}

TEST_CASE("disconnected graph")
{
    Finder f;
    Graph<int> g(false);

    Graph<int>::Node n1(g.insertNode(15));

    Graph<int>::Node n2(g.insertNode(18));

    REQUIRE(f.findShortest(g, n1, n2) == -1);
}

TEST_CASE("example graph from lab description") 
{
    Finder f;
    Graph<int> g(false);

    Graph<int>::Node n1(g.insertNode(1));
    Graph<int>::Node n2(g.insertNode(2));
    Graph<int>::Node n3(g.insertNode(3));
    Graph<int>::Node n4(g.insertNode(4));
    Graph<int>::Node n5(g.insertNode(5));

    g.insertEdge(n1, n2, 1, false);
    g.insertEdge(n2, n4, 1, false);
    g.insertEdge(n1, n3, 1 ,false);
    g.insertEdge(n4, n3, 1, false);
    g.insertEdge(n3, n5, 1, false);
    g.insertEdge(n1, n5, 1 ,false);

    REQUIRE(f.findShortest(g, n1, n5) == 1);
    REQUIRE(f.findShortest(g, n1, n4) == 2);
}

TEST_CASE("benchmark") 
{
    Finder f;
    srand(422);
    for (int n : {100, 500, 1000, 5000, 10000}) {
        Graph<int> g(false);
        std::vector<Graph<int>::Node> nodes;

        for (int i = 0; i < n; i++) {
            nodes.push_back(g.insertNode(i));
        }

        for (int i = 1; i < n; i++) { // first set of established nodes
            g.insertEdge(nodes[i-1], nodes[i], rand() % 10, false);
        }

        for (int i = 0; i < 3*n; i++) { // go through every node three times and make a "random" connection, mostly to avoid typing all of this out by hand
            g.insertEdge(nodes[rand() % n], nodes[rand() % n], 1 + rand()% 10, false);
        }

        Graph<int>::Node isolated = g.insertNode(n + 1000000000); // node completely far away forces worst case scenario

        BENCHMARK("n = " + std::to_string(n)) {
            return f.findShortest(g, nodes.front(), isolated);
        };
    }
}



