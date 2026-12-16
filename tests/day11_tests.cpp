#include <gtest/gtest.h>
#include "day11/solve.h"

TEST(Day11, Part1Example)
{
    day11::Day11Solver solver;
    EXPECT_EQ(solver.part1(R"~(
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
)~"), Solver::Solution{"3545"});
}

TEST(Day11, Part2Example)
{
    day11::Day11Solver solver;
    EXPECT_EQ(solver.part2(R"~(
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
)~"), Solver::Solution{"40"});
}
