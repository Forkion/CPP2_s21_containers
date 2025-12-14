#include "s21_main_test.h"

using s21::multiset;

TEST(multiset, constructor_empty) {
  multiset<int> ms;
  EXPECT_TRUE(ms.empty());
}

TEST(multiset, constructor_initializer_list) {
  multiset<int> ms({1, 2, 2, 3});
  EXPECT_FALSE(ms.empty());
  auto it = ms.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*(++it), 2);
  EXPECT_EQ(*(++it), 2);
  EXPECT_EQ(*(++it), 3);
  EXPECT_THROW(*(++it), std::out_of_range);
}

TEST(multiset, constructor_copy) {
  multiset<int> ms1({1, 2, 2, 3});
  multiset<int> ms2 = ms1;

  EXPECT_TRUE(ms2.contains(1));
  EXPECT_TRUE(ms2.contains(2));
  EXPECT_TRUE(ms2.contains(3));
  EXPECT_EQ(ms2.count(2), 2);

  ms1.insert(5);
  EXPECT_TRUE(ms1.contains(5));
  EXPECT_FALSE(ms2.contains(5));
}

TEST(multiset, constructor_move) {
  multiset<int> ms1({1, 2, 2, 3});
  multiset<int> ms2 = std::move(ms1);

  EXPECT_TRUE(ms2.contains(1));
  EXPECT_TRUE(ms2.contains(2));
  EXPECT_TRUE(ms2.contains(3));

  EXPECT_FALSE(ms1.contains(1));
  EXPECT_FALSE(ms1.contains(2));
  EXPECT_FALSE(ms1.contains(3));
}

TEST(multiset, constructor_move_empty) {
  multiset<int> ms1;
  multiset<int> ms2 = std::move(ms1);

  EXPECT_FALSE(ms2.contains(5));
  EXPECT_FALSE(ms1.contains(5));
}

TEST(multiset, operator_assignment) {
  multiset<int> ms1({1, 2, 2, 3});

  multiset<int> ms2;
  ms2 = std::move(ms1);

  EXPECT_TRUE(ms2.contains(1));
  EXPECT_TRUE(ms2.contains(2));

  EXPECT_FALSE(ms1.contains(1));
  EXPECT_FALSE(ms1.contains(2));
}

TEST(multiset, begin) {
  multiset<int> ms1({1, 2, 2, 3});
  auto it = ms1.begin();

  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_THROW(*it, std::out_of_range);
}

TEST(multiset, end) {
  multiset<int> ms1({1, 2, 2, 3});
  auto it = ms1.end();

  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 2);
  --it;
  --it;
  EXPECT_EQ(*it, 1);
  --it;
  EXPECT_THROW(*it, std::out_of_range);
}

TEST(multiset, empty) {
  multiset<int> ms1;
  EXPECT_EQ(ms1.size(), 0);
  EXPECT_TRUE(ms1.empty());

  multiset<int> ms2({1, 2, 2, 3});
  EXPECT_FALSE(ms2.empty());
}

TEST(multiset, size) {
  multiset<int> ms1({1, 2, 2, 3});

  EXPECT_EQ(ms1.size(), 4);

  ms1.insert(2);
  EXPECT_EQ(ms1.size(), 5);

  ms1.insert(7);
  EXPECT_EQ(ms1.size(), 6);
}

TEST(multiset, max_size) {
  multiset<int> ms1;
  EXPECT_GT(ms1.max_size(), 0);
}

TEST(multiset, clear) {
  multiset<int> ms1({1, 2, 2, 3});
  multiset<int> ms2;
  ms2.insert(3);
  ms1.insert(2);

  ms1.clear();
  EXPECT_EQ(ms1.size(), 0);
  EXPECT_TRUE(ms1.empty());

  ms2.clear();
  EXPECT_EQ(ms2.size(), 0);
  EXPECT_TRUE(ms2.empty());
}

TEST(multiset, insert) {
  multiset<int> ms1;
  ms1.insert(7);
  ms1.insert(2);
  ms1.insert(3);
  ms1.insert(2);

  EXPECT_TRUE(ms1.contains(2));
  EXPECT_TRUE(ms1.contains(3));
  EXPECT_TRUE(ms1.contains(7));
  EXPECT_EQ(ms1.count(2), 2);
  EXPECT_EQ(ms1.size(), 4);
}

TEST(multiset, erase) {
  multiset<int> ms1({1, 2, 2, 3});

  EXPECT_TRUE(ms1.contains(1));
  ms1.erase(ms1.begin());
  EXPECT_FALSE(ms1.contains(1));
  EXPECT_TRUE(ms1.contains(2));
  EXPECT_EQ(ms1.size(), 3);

  EXPECT_TRUE(ms1.contains(3));
  ms1.erase(ms1.end());
  EXPECT_FALSE(ms1.contains(3));
  EXPECT_EQ(ms1.size(), 2);
  EXPECT_EQ(ms1.count(2), 2);

  multiset<int> ms2({1, 1, 2, 3});
  auto it = ms2.begin();
  ms2.erase(it);
  EXPECT_TRUE(ms2.contains(1));
  EXPECT_EQ(ms2.count(1), 1);
  EXPECT_EQ(ms2.size(), 3);
  EXPECT_THROW(ms2.erase(it), std::out_of_range);
  EXPECT_EQ(ms2.size(), 3);

  it = ms2.begin();
  ms2.erase(it);
  EXPECT_FALSE(ms2.contains(1));

  it = ms2.begin();
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(ms2.size(), 2);
}

TEST(multiset, swap) {
  multiset<int> ms1({1, 2, 3});
  multiset<int> ms2({4, 5});

  EXPECT_EQ(ms1.size(), 3);
  EXPECT_EQ(ms2.size(), 2);

  ms1.swap(ms2);

  EXPECT_EQ(ms1.size(), 2);
  EXPECT_EQ(ms2.size(), 3);
  EXPECT_TRUE(ms1.contains(4));
  EXPECT_TRUE(ms1.contains(5));
  EXPECT_TRUE(ms2.contains(1));
  EXPECT_TRUE(ms2.contains(2));
  EXPECT_TRUE(ms2.contains(3));
}

TEST(multiset, merge) {
  multiset<int> ms1({1, 2});
  multiset<int> ms2({3, 4});

  EXPECT_EQ(ms1.size(), 2);
  EXPECT_EQ(ms2.size(), 2);

  ms1.merge(ms2);
  EXPECT_EQ(ms1.size(), 4);
  EXPECT_TRUE(ms1.contains(1));
  EXPECT_TRUE(ms1.contains(2));
  EXPECT_TRUE(ms1.contains(3));
  EXPECT_TRUE(ms1.contains(4));
  EXPECT_FALSE(ms2.contains(3));
  EXPECT_FALSE(ms2.contains(4));
  EXPECT_EQ(ms2.size(), 0);
}

TEST(multiset, count) {
  multiset<int> ms1({1, 2, 3});
  multiset<int> ms2({3, 3, 3, 4, 5});
  multiset<int> ms3({1, 2, 3, 4, 5});
  EXPECT_EQ(ms1.count(2), 1);
  EXPECT_EQ(ms2.count(3), 3);
  EXPECT_EQ(ms3.count(6), 0);
}

TEST(multiset, contains) {
  multiset<int> ms1({3, 3, 3, 4, 5});
  EXPECT_TRUE(ms1.contains(3));
  EXPECT_TRUE(ms1.contains(4));
  EXPECT_FALSE(ms1.contains(6));
}

TEST(multiset, find) {
  multiset<int> ms1({2, 3, 3, 4, 5});
  auto it = ms1.find(3);
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);

  it = ms1.find(2);
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
}

TEST(multiset, equal_range) {
  multiset<int> ms1({2, 3, 3, 4, 5});
  auto pair = ms1.equal_range(3);
  EXPECT_EQ(*pair.first, 3);
  EXPECT_EQ(*pair.second, 4);

  pair = ms1.equal_range(5);
  EXPECT_EQ(*pair.first, 5);
  EXPECT_THROW(*pair.second, std::out_of_range);
}

TEST(multiset, lower_bound) {
  multiset<int> ms1({2, 3, 3, 4, 5});
  auto it = ms1.lower_bound(3);
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);

  it = ms1.lower_bound(1);
  EXPECT_EQ(*it, 2);

  it = ms1.lower_bound(6);
  EXPECT_THROW(*it, std::out_of_range);
}

TEST(multiset, upper_bound) {
  multiset<int> ms1({2, 3, 3, 4, 5, 7});
  auto it = ms1.upper_bound(3);
  EXPECT_EQ(*it, 4);

  it = ms1.upper_bound(1);
  EXPECT_EQ(*it, 2);

  it = ms1.upper_bound(2);
  EXPECT_EQ(*it, 3);

  it = ms1.upper_bound(6);
  EXPECT_EQ(*it, 7);

  it = ms1.upper_bound(8);
  EXPECT_THROW(*it, std::out_of_range);
}