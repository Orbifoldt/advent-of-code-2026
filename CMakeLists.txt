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
find_package(GTest CONFIG REQUIRED)

# Main application
add_executable(aoc2026_cpp
        src/main.cpp
)

target_include_directories(aoc2026_cpp
        PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(aoc2026_cpp
        PRIVATE
        fmt::fmt
)

# Unit tests
enable_testing()

add_executable(aoc2026_tests
        tests/test_main.cpp
)

target_include_directories(aoc2026_tests
        PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(aoc2026_tests
        PRIVATE
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(aoc2026_tests)