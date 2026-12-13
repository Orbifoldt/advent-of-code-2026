#include <gtest/gtest.h>
#include "day05/solve.h"

TEST(Day05, Part1Example)
{
    day05::Day05Solver solver;
    EXPECT_EQ(solver.part1("[9] [*9] [/2] [1->9] [oct] [bksp]"), Solver::Solution{4268});
}

TEST(Day05, Part2Example)
{

    day05::Day05Solver solver;
    EXPECT_EQ(solver.part2("[9] [*9] [/2] [1->9] [oct] [bksp]"), Solver::Solution{35332647});
}
