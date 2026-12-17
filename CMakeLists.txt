cmake_minimum_required(VERSION 3.23)

project(aoc2026_cpp
        VERSION 1.0.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependencies
find_package(fmt CONFIG REQUIRED)
find_package(Z3 REQUIRED)
find_package(GTest CONFIG REQUIRED)

# Shared application library
add_library(aoc2026_lib
        src/common/input.cpp
        src/day01/solve.cpp
        src/day02/solve.cpp
        src/day03/solve.cpp
        src/common/solver.h
        src/day04/solve.cpp
        src/day05/solve.cpp
        src/day06/solve.cpp
        src/day07/solve.cpp
        src/day08/solve.cpp
        src/day09/solve.cpp
        src/day10/solve.cpp
        src/day11/solve.cpp
        src/day12/solve.cpp
        # <<Add new day solvers above this line>>
)

target_include_directories(aoc2026_lib
        PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)
target_link_libraries(aoc2026_lib
        PRIVATE
        z3::libz3
)

# Main application
add_executable(aoc2026_cpp
        src/main.cpp
)

target_link_libraries(aoc2026_cpp
        PRIVATE
        aoc2026_lib
        fmt::fmt
)

# Unit tests
enable_testing()

add_executable(aoc2026_tests
        tests/test_main.cpp
        tests/day01_tests.cpp
        tests/day02_tests.cpp
        tests/day03_tests.cpp
        tests/day04_tests.cpp
        tests/day05_tests.cpp
        tests/day06_tests.cpp
        tests/day07_tests.cpp
        tests/day08_tests.cpp
        tests/day09_tests.cpp
        tests/day10_tests.cpp
        tests/day11_tests.cpp
        tests/day12_tests.cpp
        # <<Add new day tests above this line>>
)

target_link_libraries(aoc2026_tests
        PRIVATE
        aoc2026_lib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(aoc2026_tests)