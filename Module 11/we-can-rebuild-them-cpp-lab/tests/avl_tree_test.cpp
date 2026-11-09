#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/avl.hpp"
#include <sstream>
/*
TEST_CASE( "sample test case" ) {
    AVL<int> tree;

    tree.add_to_end(2);
    tree.add_to_end(4);
    tree.add_to_end(7);
    tree.add_to_end(77);

    size_t left_child = tree.left(tree.root());
    size_t right_child = tree.right(tree.root());
    size_t second_left = tree.left(tree.left(tree.root()));
    size_t parent = tree.parent(second_left);
    
    
    REQUIRE(tree.root_value() == 2);
    REQUIRE(tree.end_value() == 77);
    REQUIRE(left_child == 1);
    REQUIRE(right_child == 2);
    REQUIRE(second_left == 3);
    REQUIRE(parent == 1);
    REQUIRE(tree.end() == 3);
    REQUIRE(tree.value_at(3) == 77);

    tree.swap(3, tree.root());

    REQUIRE(tree.root_value() == 77);
    REQUIRE(tree.end_value() == 2);

    REQUIRE(tree.get_size() == 4);
    REQUIRE(!tree.is_empty());

    REQUIRE(!tree.has_left(3));
    REQUIRE(!tree.has_right(3));

    REQUIRE(tree.has_left(0));
    REQUIRE(tree.has_right(0));

    tree.remove();

    REQUIRE(tree.root_value() == 2);
    REQUIRE(tree.get_size() == 3);
    REQUIRE(!tree.has_left(2));
    REQUIRE(!tree.has_right(2));
    REQUIRE(!tree.is_empty());

}
    

TEST_CASE("BST insert test") {
    AVL t;
    
    t.insert(t.root(), 4);
    REQUIRE(t.get_size() == 1);
    
    t.insert(t.root(), 0);
    REQUIRE(t.get_size() == 2);
    
    t.insert(t.root(), -1);
    REQUIRE(t.get_size() == 3);
    REQUIRE(t.get_vec_length() == 4);
   
    t.insert(6);
    REQUIRE(t.get_size() == 4);
    REQUIRE(t.get_vec_length() == 4);

    t.insert(8);
    REQUIRE(t.get_size() == 5);
    REQUIRE(t.get_vec_length() == 7);

    std::ostringstream out1;
    t.seralize(out1);
    REQUIRE(out1.str() == "4, 0, 6, -1, X, X, 8");

    t.remove(6);

    std::ostringstream out2;
    t.seralize(out2);
    REQUIRE(out2.str() == "4, 0, 8, -1, X, X, X");
  
    t.remove(0);

    std::ostringstream out3;
    t.seralize(out3);
    REQUIRE(out3.str() == "4, -1, 8, X, X, X, X");
    

    /* tree.insert(tree.root(), 2);
    tree.insert(tree.root(), 7);
    tree.insert(tree.root(), 77);
    /*
    REQUIRE(tree.has_child(tree.root()));
    REQUIRE(!tree.has_child(tree.right(tree.root())));

    REQUIRE(tree.height(2) == -1);

    REQUIRE(tree.value_at(tree.left(tree.root())) == 2);
    */

TEST_CASE("AVL Test 1") {
    AVL t;

    t.insert(4);
    t.insert(0);
    t.insert(-1);

    std::ostringstream out;
    t.seralize(out);
    REQUIRE(out.str() == "0, -1, 4");
}

TEST_CASE("AVL Test 2") {
    AVL t;

    t.insert(4);
    t.insert(0);
    t.insert(2);

    std::ostringstream out;
    t.seralize(out);
    REQUIRE(out.str() == "2, 0, 4");
}

TEST_CASE("AVL Test 3") {
    AVL t;

    t.insert(4);
    t.insert(8);
    t.insert(6);

    std::ostringstream out;
    t.seralize(out);
    REQUIRE(out.str() == "6, 4, 8");
}

TEST_CASE("AVL Test 4") {
    AVL t;

    t.insert(1);
    t.insert(2);
    t.insert(3);
    t.insert(4);
    t.insert(5);
    t.insert(6);
    t.insert(7);


    std::ostringstream out;
    t.seralize(out);
    REQUIRE(out.str() == "4, 2, 6, 1, 3, 5, 7");

    t.remove(7);

    std::ostringstream out2;
    t.seralize(out2);
    REQUIRE(out2.str() == "4, 2, 6, 1, 3, 5");
}



