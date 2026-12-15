//   Copyright 2026 Igor
#include <stdexcept>
#include <string>
#include <utility>

#include "../LibVector/Vector.h"
#include "gtest/gtest.h"

TEST(VectorTest, IteratorBasic) {
  Vector<int> v{1, 2, 3, 4, 5};
  int sum = 0;
  for (auto it = v.begin(); it != v.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 15);
}

TEST(VectorTest, IteratorDecrement) {
  Vector<int> v{1, 2, 3};
  auto it = v.end();
  --it;
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
}

TEST(VectorTest, IteratorArithmetic) {
  Vector<int> v{10, 20, 30, 40, 50};
  auto it = v.begin();
  it += 2;
  EXPECT_EQ(*it, 30);
  it -= 1;
  EXPECT_EQ(*it, 20);
}

TEST(VectorTest, EmptyVectorIterator) {
  Vector<int> v;

  EXPECT_NO_THROW({
    auto b = v.begin();
    auto e = v.end();
    EXPECT_EQ(b, e);
  });
}

TEST(VectorTest, ConstIterator) {
  const Vector<int> v{1, 2, 3};
  int sum = 0;
  for (auto it = v.cbegin(); it != v.cend(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 6);
}

TEST(VectorTest, ManyPushFrontAndBack) {
  Vector<int> v;
  for (int i = 0; i < 100; ++i) {
    if (i % 2 == 0)
      v.pushBack(i);
    else
      v.pushFront(i);
  }
  EXPECT_EQ(v.size(), 100u);
}

TEST(VectorTest, OutputOperator) {
  Vector<int> v{1, 2, 3};
  std::stringstream ss;
  ss << v;
  EXPECT_EQ(ss.str(), "1 2 3 ");
}

TEST(VectorTest, InputOperator) {
  std::stringstream ss("10 20 30");
  Vector<int> v;
  ss >> v;
  EXPECT_EQ(v.size(), 3u);
  EXPECT_EQ(v[0], 10);
  EXPECT_EQ(v[2], 30);
}
