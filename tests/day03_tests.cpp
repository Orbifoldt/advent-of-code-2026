#include <gtest/gtest.h>
#include "day03/solve.h"

TEST(Day03, Part1Example)
{
    const std::string input = R"(
#.#.#
.....
#.#.#
.....
#.#.#
)";

    day03::Day03Solver solver;
    EXPECT_EQ(solver.part1(input), 5);
}

TEST(Day03, Part2Example)
{
    const std::string input = R"(
#.#.#
.....
#.#.#
.....
#.#.#
)";

    day03::Day03Solver solver;
    EXPECT_EQ(solver.part2(input), 6);
}

TEST(Day03, Part2Example2)
{
    const std::string input = R"(
#######
#######
#######
#######
#######
#######
#######
)";

    day03::Day03Solver solver;
    EXPECT_EQ(solver.part2(input), 196);
}
