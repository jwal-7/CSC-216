#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/HuffmanCompressor.hpp"
#include <sstream>
/*
TEST_CASE("makeFrequencyHashmap") 
{
  HuffmanComp comp;

  comp.makeFrequencyHashmap("test");

  std::ostringstream outs;
  
  comp.printUnordered(outs);

  REQUIRE(outs.str() == "{\n"
    "    \"s\": 1\n"
    "    \"e\": 1\n"
    "    \"t\": 2\n"
    "}\n"
    );
}
*/

TEST_CASE("compress") 
{
  HuffmanComp comp;

  std::string input = "dogs do not spot hot pots or cats";
  
  std::string test = comp.compress(input);

  REQUIRE(test.size() == 105); // size pulled from doing same phrase on the provided huffman encoder resource

  std::string test2 = comp.decompress(test);

  REQUIRE(test2 == input);
}

TEST_CASE("compress 2") 
{
  HuffmanComp comp;

  std::string input = "test";
  
  std::string test = comp.compress(input);

  REQUIRE(test.size() == 6); // size pulled from doing same phrase on the provided huffman encoder resource

  std::string test2 = comp.decompress(test);

  REQUIRE(test2 == input);
}
