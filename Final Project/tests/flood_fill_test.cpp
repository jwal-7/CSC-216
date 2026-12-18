#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/flood_fill.hpp"

TEST_CASE("benchmarks")
{
    for (int n : {100, 200, 300, 400, 500, 600, 700, 800, 900, 1000}) 
    {
        std::vector<std::vector<std::string>> grid(n, std::vector<std::string>(n , " ")); // makes empty grid based on size of n 
        int mid = (n / 2) - 1;
        std::string block = "\u2588";

        BENCHMARK(std::to_string(n) + " x " + std::to_string(n) + " grid size"){
            return growAndShrink(grid, mid, mid, block);
        };
    }
    
}


