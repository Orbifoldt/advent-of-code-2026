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

    EXPECT_EQ(day03::part1(input), 5);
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

    EXPECT_EQ(day03::part2(input), 6);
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

    EXPECT_EQ(day03::part2(input), 196);
}
