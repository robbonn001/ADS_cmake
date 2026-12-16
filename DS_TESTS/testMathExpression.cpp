// Copyright 2026 Igor
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "MathExpression.h"

TEST(MathExpression, Test1) { MathExpression expr("2 + 3 * 4"); }

TEST(MathExpression, Test2) { MathExpression expr("(2 + 3) * 4"); }

TEST(MathExpression, Test3) { MathExpression expr("2 ^ 3 ^ 2"); }

TEST(MathExpression, Test4) {
  MathExpression expr("12.5  * ( 0.4 + 3.1 ) / 2.0");
}

TEST(MathExpression, Test5) { MathExpression expr("-5 + 3"); }

TEST(MathExpression, Test6) {
  EXPECT_THROW(MathExpression expr("(-5 + 3) * -(-2)"), std::invalid_argument);
}

TEST(MathExpression, Test7) {
  EXPECT_THROW(MathExpression expr("sin(-x) + -cos(x)"), std::invalid_argument);
}