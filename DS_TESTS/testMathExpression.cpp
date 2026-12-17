// Copyright 2026 Igor
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "MathExpression.h"

TEST(MathExpression, Test1) {
  EXPECT_NO_THROW({
    MathExpression expr("2 + 3 * 4");
    EXPECT_EQ(expr.calculate(), 14.0);
  });
}

TEST(MathExpression, Test2) {
  EXPECT_NO_THROW({
    MathExpression expr("(2 + 3) * 4");
    EXPECT_EQ(expr.calculate(), 20.0);
  });
}

TEST(MathExpression, Test3) {
  EXPECT_NO_THROW({
    MathExpression expr("2 ^ 3 ^ 2");
    EXPECT_EQ(expr.calculate(), 512.0);
  });
}

TEST(MathExpression, Test4) {
  EXPECT_NO_THROW({
    MathExpression expr("12.5  * ( 0.4 + 3.1 ) / 2.0");
    EXPECT_EQ(expr.calculate(), 21.875);
  });
}

TEST(MathExpression, Test5) {
  EXPECT_NO_THROW({
    MathExpression expr("-5 + 3");
    EXPECT_EQ(expr.calculate(), -2.0);
  });
}

TEST(MathExpression, Test6) {
  EXPECT_THROW(MathExpression expr("(-5 + 3) * -(-2)"), std::invalid_argument);
}

TEST(MathExpression, Test7) {
  EXPECT_THROW(MathExpression expr("sin(-x) + -cos(x)"), std::invalid_argument);
}

TEST(MathExpression, Test8) {
  MathExpression expr1("x + y * 2");
  expr1.setVariableValue("x", 3);
  expr1.setVariableValue("y", 4);
  EXPECT_EQ(expr1.calculate(), 11.0);
  MathExpression expr2("a + b - c");
  expr2.setVariableValue("a", 10);
  expr2.setVariableValue("b", 5);
  expr2.setVariableValue("c", 3);
  EXPECT_EQ(expr2.calculate(), 12.0);
}

TEST(MathExpression, Test9) {
  MathExpression expr("sin(cos(tg(0.5)))");
  EXPECT_NEAR(expr.calculate(), 0.75421075603261245, MathExpression::EPS);
}

TEST(MathExpression, Test10) {
  MathExpression expr("abs(-10) + lg(100)");
  EXPECT_NEAR(expr.calculate(), 12.0, MathExpression::EPS);
}

TEST(MathExpression, Test11) {
  EXPECT_THROW(MathExpression expr1(""), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2(" "), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3("2 + @"), std::invalid_argument);
}

TEST(MathExpression, Test12) {
  EXPECT_THROW(MathExpression expr1("2 + * 3"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("2 + -3"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3("--5"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr4("2 ^ -3"), std::invalid_argument);
}

TEST(MathExpression, Test13) {
  EXPECT_THROW(MathExpression expr1("+2"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("2 +"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3("(* 3 + 1)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr4("(2 + 3 *)"), std::invalid_argument);
}

TEST(MathExpression, Test14) {
  EXPECT_THROW(MathExpression expr1("()"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("2 + ()"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3("sin()"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr4("sin( + 1)"), std::invalid_argument);
}

TEST(MathExpression, Test15) {
  EXPECT_THROW(MathExpression expr1("2x"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("x2"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3("2(x + 1)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr4("(2 + 1)(3 + 4)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr5("x sin(x)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr6("2 3"), std::invalid_argument);
}

TEST(MathExpression, Test16) {
  EXPECT_THROW(MathExpression expr1("(2 + 3"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("2 + 3)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3("((2 + 3)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr4("sin(2 + 3"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr5(")2 + 3("), std::invalid_argument);
}

TEST(MathExpression, Test17) {
  EXPECT_THROW(MathExpression expr1("abc(5)"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("var + 1"), std::invalid_argument);
}

TEST(MathExpression, Test18) {
  EXPECT_THROW(MathExpression expr1("12.3.4"), std::invalid_argument);
  EXPECT_THROW(MathExpression expr2("12."), std::invalid_argument);
  EXPECT_THROW(MathExpression expr3(".5"), std::invalid_argument);
}
