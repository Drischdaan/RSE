#include <gtest/gtest.h>

#include "Sample.hpp"

TEST(SampleTests, CalculatesFirstFibonacciNumbers)
{
  EXPECT_EQ(CalculateFibonacci(0), 0ull);
  EXPECT_EQ(CalculateFibonacci(1), 1ull);
  EXPECT_EQ(CalculateFibonacci(2), 1ull);
  EXPECT_EQ(CalculateFibonacci(10), 55ull);
}

TEST(SampleTests, CalculatesLargestFibonacciNumberThatFits)
{
  EXPECT_EQ(CalculateFibonacci(93), 12200160415121876738ull);
}
