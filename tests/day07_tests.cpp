#include <gtest/gtest.h>
#include "day07/solve.h"

TEST(Day07, Part1Example)
{
    day07::Day07Solver solver;
    EXPECT_EQ(solver.part1(R"(
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
)"), Solver::Solution{"10185,13797"});
}

TEST(Day07, Part2Example)
{
    // day07::Day07Solver solver;
    // EXPECT_EQ(solver.part2(input), Solver::Solution{expected});
    GTEST_SKIP() << "Add the Part 2 example input and expected answer.";
}
