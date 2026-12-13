#include <gtest/gtest.h>
#include "day08/solve.h"

TEST(Day08, Part1Example)
{
    day08::Day08Solver solver;
    EXPECT_EQ(solver.part1(R"(
Seed: abcde
Password start: 60
Password length: 8
)"), Solver::Solution{"dceacbed"});
}

TEST(Day08, Part2Example)
{
    day08::Day08Solver solver;
    EXPECT_EQ(solver.part2(R"(
Seed: abcde
Password start: 60
Password length: 8
)"), Solver::Solution{"edebcaac"});
    }
