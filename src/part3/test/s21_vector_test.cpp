#include "s21_main_test.h"

using s21::vector;

TEST(vector, insert_many) {
  vector<int> vector1({1, 2, 3});
  EXPECT_EQ(vector1.size(), 3);

  auto it = vector1.insert_many(vector1.begin() + 1, 4, 5, 6);
  EXPECT_EQ(vector1.size(), 6);
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
  EXPECT_EQ(*++it, 2);

  it = vector1.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*++it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 3);
}

TEST(vector, insert_many_back) {
  vector<int> vector1({1, 2, 3});
  EXPECT_EQ(vector1.size(), 3);

  vector1.insert_many_back(4, 5, 6);
  EXPECT_EQ(vector1.size(), 6);

  auto it = vector1.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 3);
  EXPECT_EQ(*++it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
}