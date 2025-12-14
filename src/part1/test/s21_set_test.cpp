#include "s21_main_test.h"

using s21::set;

TEST(set, constructor_empty) {
  set<int> set1;
  EXPECT_TRUE(set1.empty());
}

TEST(set, constructor_initializer_list) {
  set<int> set1({11, 3, 5});
  EXPECT_FALSE(set1.empty());
  EXPECT_EQ(*set1.begin(), 3);
  EXPECT_EQ(*set1.find(11), 11);
}

TEST(set, constructor_copy) {
  set<int> set1({1, 2, 3, 4, 5, 6});
  set<int> set2(set1);
  for (auto i = set1.begin(), j = set2.begin(); i != set1.end(); ++i, ++j) {
    EXPECT_TRUE(*i == *j);
  }
}

TEST(set, constructor_move) {
  set<int> set1({1, 2, 3, 4, 5, 6});
  set<int> set2(set1);
  set<int> set3(std::move(set1));
  for (auto i = set2.begin(), j = set3.begin(); i != set2.end(); ++i, ++j) {
    EXPECT_TRUE(*i == *j);
  }
  EXPECT_TRUE(set1.empty());
}

TEST(set, constructor_equall) {
  set<int> set1({1, 2, 3, 4, 5, 6});
  set<int> set2(set1);
  set<int> set3;
  set3 = std::move(set1);
  for (auto i = set2.begin(), j = set3.begin(); i != set2.end(); ++i, ++j) {
    EXPECT_TRUE(*i == *j);
  }
  EXPECT_TRUE(set1.empty());
}

TEST(set, begin) {
  set<int> set1({6, 5, 4, 3, 2, 1});
  auto it = set1.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 3);
  EXPECT_EQ(*++it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 6);
}

TEST(set, end) {
  set<int> set1({6, 5, 4, 3, 2, 1});
  int i = 1;
  for (auto it = set1.begin(); it != set1.end(); ++it) {
    EXPECT_EQ(*it, i++);
  }
}

TEST(set, empty) {
  set<int> set1;
  set<int> set2({1, 2, 3});
  EXPECT_TRUE(set1.empty());
  EXPECT_FALSE(set2.empty());
}

TEST(set, size) {
  set<int> set1;
  set<int> set2({1, 2, 3, 4, 5});
  EXPECT_EQ(set1.size(), 0);
  EXPECT_EQ(set2.size(), 5);
}

TEST(set, max_size) {
  set<int> set1({1, 2, 3, 4, 5});
  EXPECT_GE(set1.max_size(), 1);
}

TEST(set, clear) {
  set<int> set1({1, 2, 3, 4, 5});
  EXPECT_EQ(set1.size(), 5);

  set1.clear();
  EXPECT_EQ(set1.size(), 0);
}

TEST(set, insert) {
  set<int> set1;
  set1.insert(5);
  set1.insert(3);
  set1.insert(1);

  EXPECT_EQ(set1.size(), 3);
  auto it = set1.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*++it, 3);
  EXPECT_EQ(*++it, 5);

  auto pair = set1.insert(6);
  EXPECT_TRUE(pair.second);
  EXPECT_EQ(*pair.first, 6);

  pair = set1.insert(4);
  EXPECT_TRUE(pair.second);
  EXPECT_EQ(*pair.first, 4);
  EXPECT_EQ(*++pair.first, 5);

  pair = set1.insert(4);
  EXPECT_FALSE(pair.second);
  EXPECT_EQ(*pair.first, 4);
}

TEST(set, erase) {
  set<int> set1({1, 2, 3, 4, 5});
  EXPECT_EQ(set1.size(), 5);

  EXPECT_TRUE(set1.contains(3));
  set1.erase(set1.find(3));
  EXPECT_FALSE(set1.contains(3));

  EXPECT_TRUE(set1.contains(1));
  set1.erase(set1.begin());
  EXPECT_FALSE(set1.contains(1));

  EXPECT_EQ(set1.size(), 3);
}

TEST(set, swap) {
  set<int> set1({1, 2, 3});
  set<int> set2({4, 5});
  EXPECT_EQ(set1.size(), 3);
  EXPECT_EQ(set2.size(), 2);

  set1.swap(set2);
  EXPECT_EQ(set1.size(), 2);
  EXPECT_EQ(set2.size(), 3);

  EXPECT_TRUE(set1.contains(4));
  EXPECT_TRUE(set1.contains(5));
  EXPECT_TRUE(set2.contains(1));
  EXPECT_TRUE(set2.contains(2));
  EXPECT_TRUE(set2.contains(3));
}

TEST(set, merge) {
  set<int> set1({1, 2, 3});
  set<int> set2({4, 5});
  EXPECT_EQ(set1.size(), 3);
  EXPECT_EQ(set2.size(), 2);

  set1.merge(set2);
  EXPECT_EQ(set1.size(), 5);
  EXPECT_EQ(set2.size(), 0);

  EXPECT_TRUE(set1.contains(4));
  EXPECT_TRUE(set1.contains(5));
  EXPECT_TRUE(set1.contains(1));
  EXPECT_TRUE(set1.contains(2));
  EXPECT_TRUE(set1.contains(3));
}

TEST(set, find) {
  set<int> set1({1, 2, 3, 4, 5});
  EXPECT_EQ(set1.size(), 5);

  auto it = set1.find(3);
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(*++it, 4);

  it = set1.find(0);
  EXPECT_EQ(it, nullptr);
}

TEST(set, contains) {
  set<int> set1({1, 2, 3, 4, 5});
  EXPECT_EQ(set1.size(), 5);

  EXPECT_TRUE(set1.contains(1));
  EXPECT_TRUE(set1.contains(3));
  EXPECT_TRUE(set1.contains(5));

  EXPECT_FALSE(set1.contains(0));
  EXPECT_FALSE(set1.contains(6));
}
