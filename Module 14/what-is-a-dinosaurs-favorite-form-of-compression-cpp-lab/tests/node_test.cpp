#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/Node.hpp"

TEST_CASE("operator test") 
{
    Node<char> n1 = Node<char>('a', 1);
    Node<char> n2 = Node<char>('c', 4);
    REQUIRE(n2 > n1);
    REQUIRE(n1 < n2);
}

TEST_CASE("parent and children test") 
{
    Node n1 = Node('a', 1);
    Node n2 = Node('c', 4);
    
    int commonParent = n1.getPrio() + n2.getPrio();

    Node<char>* parent = new Node(static_cast<char>(commonParent),commonParent);
    Node<char>* tp1 = &n1;
    Node<char>* tp2 = &n2;

    n1.setParent(parent);
    n2.setParent(parent);
    parent->setLeft(tp1);
    parent->setRight(tp2);

    REQUIRE(parent->left()->getData() == 'a');
    REQUIRE(parent->left()->getPrio() == 1);
    REQUIRE(parent->right()->getData() == 'c');
    REQUIRE(parent->right()->getPrio() == 4);
    REQUIRE(n1.parent()->getData() == 5);
    REQUIRE(n2.parent()->getData() == 5);
    REQUIRE(n1.parent()->getPrio() == 5);
    REQUIRE(n2.parent()->getPrio() == 5);
}


