#include "s21_main_test.h"

using s21::list;

TEST(list, insert_many) {
  list<int> list1({1, 2, 3});
  EXPECT_EQ(list1.size(), 3);

  auto it = list1.insert_many(++list1.begin(), 4, 5, 6);
  EXPECT_EQ(list1.size(), 6);
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
  EXPECT_EQ(*++it, 2);

  it = list1.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*++it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 3);
}

TEST(list, insert_many_back) {
  list<int> list1({1, 2, 3});
  EXPECT_EQ(list1.size(), 3);

  list1.insert_many_back(4, 5, 6);
  EXPECT_EQ(list1.size(), 6);

  auto it = list1.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 3);
  EXPECT_EQ(*++it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
}

TEST(list, insert_many_front) {
  list<int> list1({1, 2, 3});
  EXPECT_EQ(list1.size(), 3);

  list1.insert_many_front(4, 5, 6);
  EXPECT_EQ(list1.size(), 6);

  auto it = list1.begin();
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
  EXPECT_EQ(*++it, 1);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 3);
}
