#include <gtest/gtest.h>

TEST(ExampleTest, AdditionWorks)
{
    EXPECT_EQ(2 + 2, 4);
}

TEST(ExampleTest, StringComparisonWorks)
{
    EXPECT_EQ("Hello", std::string("Hello"));
}