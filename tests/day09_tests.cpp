#include <gtest/gtest.h>
#include "day09/solve.h"

TEST(Day09, Part1Example)
{
    day09::Day09Solver solver;
    EXPECT_EQ(solver.part1(R"~(
..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........
)~"), Solver::Solution{"1853455"});
}

TEST(Day09, Part2Example)
{
    day09::Day09Solver solver;
    EXPECT_EQ(solver.part2(R"~(
..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........
)~"), Solver::Solution{"2663193"});
}
