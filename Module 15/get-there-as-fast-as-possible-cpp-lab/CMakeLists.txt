cmake_minimum_required(VERSION 3.24)

project(get_there_as_fast_as_possible)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(main main.cpp src/Graph.hpp)
add_executable(graph_test tests/graph_test.cpp src/Graph.hpp)
add_executable(finder_test tests/finder_test.cpp src/Finder.hpp)

target_link_libraries(graph_test PRIVATE Catch2::Catch2WithMain)
target_link_libraries(finder_test PRIVATE Catch2::Catch2WithMain)
