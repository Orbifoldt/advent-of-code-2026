#include <gtest/gtest.h>
#include "day02/solve.h"

TEST(Day02, Part1Example)
{
    const std::string input = "obbvb\n";

    day02::Day02Solver solver;
    EXPECT_EQ(Solver::Solution{16}, solver.part1(input));
}

TEST(Day02, Part2Example)
{
    const std::string input = "rybryb\n";
    day02::Day02Solver solver;
    EXPECT_EQ(Solver::Solution{32}, solver.part2(input));
}

TEST(Day02, Part2Example2)
{
    const std::string input = "groovyyoyo\n";
    day02::Day02Solver solver;
    EXPECT_EQ(Solver::Solution{55}, solver.part2(input));
}

TEST(Day02, Part2Example3)
{
    const std::string input = "roygbvroygbvroygbv\n";
    day02::Day02Solver solver;
    EXPECT_EQ(Solver::Solution{103}, solver.part2(input));
}
