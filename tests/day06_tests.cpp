#include <gtest/gtest.h>
#include "day06/solve.h"

TEST(Day06, Part1Example)
{
    day06::Day06Solver solver;
    const std::string input = R"(
7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
)";
    EXPECT_EQ(solver.part1(input), Solver::Solution{6});
}

TEST(Day06, Part2Example)
{
    // day06::Day06Solver solver;
    // EXPECT_EQ(solver.part2(input), Solver::Solution{expected});
    GTEST_SKIP() << "Add the Part 2 example input and expected answer.";
}
