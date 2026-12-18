cmake_minimum_required(VERSION 3.24)

project(flood_fill)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(main src/main.cpp)
add_executable(flood_fill_test tests/flood_fill_test.cpp src/flood_fill.hpp)

target_link_libraries(flood_fill_test PRIVATE Catch2::Catch2WithMain)


