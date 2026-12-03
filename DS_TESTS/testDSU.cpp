// Copyright 2026 Igor
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "../LibDSU/DSU.h"

TEST(TestDSU, Constructor) {
  DSU dsu(10);
  EXPECT_EQ(dsu.getSize(), 10);
}

TEST(TestDSU, find) {
  DSU dsu(10);
  for (size_t i = 1; i <= dsu.getSize(); ++i) {
    EXPECT_EQ(dsu.find(i), i);
  }
}

TEST(TestDSU, join) {
  DSU dsu(10);
  dsu.join(2, 3);
  dsu.join(3, 4);  // 2 3 4
  EXPECT_EQ(dsu.find(2), 2);
  EXPECT_EQ(dsu.find(3), 2);
  EXPECT_EQ(dsu.find(4), 2);

  dsu.join(5, 6);

  EXPECT_EQ(dsu.find(6), 5);

  dsu.join(6, 3);  // 2 3 4 5 6

  EXPECT_EQ(dsu.find(2), 2);
  EXPECT_EQ(dsu.find(3), 2);
  EXPECT_EQ(dsu.find(4), 2);
  EXPECT_EQ(dsu.find(5), 2);
  EXPECT_EQ(dsu.find(6), 2);
}
