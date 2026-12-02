#include <gtest/gtest.h>
#include "day01/solve.h"

TEST(Day01, Part1Example) {
    const std::string input = R"(
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

    EXPECT_EQ(day01::part1(input), 186276);
}


TEST(Day01, Part2Example) {
    const std::string input = R"(
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

    int answer = day01::part2(input);
    EXPECT_EQ(answer, 193050);
}

