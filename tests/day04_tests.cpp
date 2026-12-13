#include <gtest/gtest.h>
#include "day04/solve.h"

TEST(Day04, Part1Example1)
{
    day04::Day04Solver solver;
    const std::string input = "o??v???y\n";
    EXPECT_EQ(solver.part1(input), Solver::Solution{5});
}

TEST(Day04, Part1Example2)
{
    day04::Day04Solver solver;
    const std::string input = "???";
    EXPECT_EQ(solver.part1(input), Solver::Solution{1});
}

TEST(Day04, Part1Example3)
{
    day04::Day04Solver solver;
    const std::string input = "??bg?v??";
    EXPECT_EQ(solver.part1(input), Solver::Solution{4});
}

TEST(Day04, Part1Bug1)
{
    day04::Day04Solver solver;
    const std::string input = "grr";
    EXPECT_EQ(solver.part1(input), Solver::Solution{3});
}

TEST(Day04, Part1Bug2)
{
    day04::Day04Solver solver;
    const std::string input = "yb?r?";
    EXPECT_EQ(solver.part1(input), Solver::Solution{4});
}

TEST(Day04, Part1Bug3)
{
    day04::Day04Solver solver;
    const std::string input = "vyv?v?r";
    EXPECT_EQ(solver.part1(input), Solver::Solution{7});
}

TEST(Day04, Part1Example)
{
    day04::Day04Solver solver;
    const std::string input = R"(
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
)";
    EXPECT_EQ(solver.part1(input), Solver::Solution{16});
}


TEST(Day04, Part2Example)
{
    day04::Day04Solver solver;
    const std::string input = R"(
rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r
)";
    EXPECT_EQ(solver.part2(input), Solver::Solution{16});
}
