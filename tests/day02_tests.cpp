#include <gtest/gtest.h>
#include "day02/solve.h"

TEST(Day02, Part1Example)
{
    const std::string input = "obbvb\n";

    EXPECT_EQ(16, day02::part1(input));
}

TEST(Day02, Part2Example)
{
    const std::string input = "rybryb\n";
    EXPECT_EQ(32, day02::part2(input));
}

TEST(Day02, Part2Example2)
{
    const std::string input = "groovyyoyo\n";
    EXPECT_EQ(55, day02::part2(input));
}

TEST(Day02, Part2Example3)
{
    const std::string input = "roygbvroygbvroygbv\n";
    EXPECT_EQ(103, day02::part2(input));
}
