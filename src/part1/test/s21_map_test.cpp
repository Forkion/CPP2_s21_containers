#include "s21_main_test.h"

using s21::map;

TEST(map, constructor_empty) {
  map<int, int> map1;
  EXPECT_TRUE(map1.empty());
}

TEST(map, constructor_initializer_list) {
  map<int, int> map1({std::pair<int, int>{11, 2}, {88, 5}});
  EXPECT_FALSE(map1.empty());
  EXPECT_EQ((*map1.begin()).key, 11);
  EXPECT_EQ(*map1.search(88), 5);
}

TEST(map, constructor_copy) {
  map<int, int> map1({std::pair<int, int>{1, 2}, {3, 4}, {5, 6}});
  map<int, int> map2(map1);
  for (auto i = map1.begin(), j = map2.begin(); i != map1.end(); ++i, ++j) {
    EXPECT_TRUE(i->key == j->key);
    EXPECT_TRUE(i->value == j->value);
  }
}

TEST(map, constructor_move) {
  map<int, int> map1({std::pair<int, int>{1, 2}, {3, 4}, {5, 6}});
  map<int, int> map2(map1);
  map<int, int> map3(std::move(map1));
  for (auto i = map2.begin(), j = map3.begin(); i != map2.end(); ++i, ++j) {
    EXPECT_TRUE(i->key == j->key);
    EXPECT_TRUE(i->value == j->value);
  }
  EXPECT_TRUE(map1.empty());
}

TEST(map, constructor_equall) {
  map<int, int> map1({std::pair<int, int>{1, 2}, {3, 4}, {5, 6}});
  map<int, int> map2(map1);
  map<int, int> map3;
  map3 = std::move(map1);
  for (auto i = map2.begin(), j = map3.begin(); i != map2.end(); ++i, ++j) {
    EXPECT_TRUE(i->key == j->key);
    EXPECT_TRUE(i->value == j->value);
  }
  EXPECT_EQ(map1.empty(), 1);
}

TEST(map, at) {
  map<int, int> map1({std::pair<int, int>{1, 1}, {2, 2}, {3, 3}});
  EXPECT_EQ(map1.at(1), 1);
  EXPECT_EQ(map1.at(2), 2);
  EXPECT_EQ(map1.at(3), 3);
  EXPECT_THROW(map1.at(4), std::out_of_range);
}

TEST(map, braces) {
  map<int, int> map1;
  map1[5];
  map1[10] = 100;
  EXPECT_EQ(map1[5], 0);
  EXPECT_EQ(map1[10], 100);
}

TEST(map, begin) {
  map<int, int> map1({std::pair<int, int>{6, 5}, {4, 3}, {2, 1}});
  auto i = map1.begin();
  EXPECT_EQ(i->key, 2);
  EXPECT_EQ(i->value, 1);
}

TEST(map, end) {
  map<int, int> map1({std::pair<int, int>{6, 5}, {4, 3}, {2, 1}});
  map<int, int> map2(map1);
  for (auto it = map1.begin(); it != map1.end(); ++it) {
    EXPECT_EQ(map2[it->key], it->value);
  }
}

TEST(map, size) {
  map<int, int> map1({std::pair<int, int>{1, 2}, {3, 4}, {5, 6}});
  EXPECT_EQ(map1.size(), 3);
  map1.clear();
  EXPECT_TRUE(map1.empty());
  EXPECT_GT(map1.max_size(), 1);
  EXPECT_EQ(map1.size(), 0);
}

TEST(map, clear) {
  map<int, int> map1;

  map1.insert(1, 1);
  map1.insert(2, 2);
  map1.insert(3, 3);

  EXPECT_EQ(map1.size(), 3);

  map1.clear();

  EXPECT_EQ(map1.size(), 0);
  EXPECT_EQ(map1.search(1), nullptr);
  EXPECT_EQ(map1.search(2), nullptr);
}

TEST(map, insert) {
  map<int, int> map1;
  map1.insert(0, 9);
  auto i = map1.begin();
  EXPECT_EQ(i->key, 0);
  EXPECT_EQ(i->value, 9);
}

// Тест для метода insert с использованием пары value_type
TEST(map, insert_pair) {
  map<int, int> map1;

  auto result = map1.insert({1, 1});
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);

  result = map1.insert({1, 10});
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);
}

TEST(map, insert_key_value) {
  map<int, int> map1;

  auto result = map1.insert(1, 1);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);

  result = map1.insert(1, 10);
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);
}

TEST(map, insert_or_assign) {
  map<int, int> map1;

  auto result = map1.insert_or_assign(1, 1);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);

  result = map1.insert_or_assign(1, 10);
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 10);
}

TEST(map, erase) {
  map<int, int> map1;
  map1.insert(1, 1);
  map1.insert(2, 2);
  map1.insert(3, 3);
  EXPECT_EQ(map1.size(), 3);

  auto it = map1.begin();
  for (int size = map1.size(); it != map1.end(); --size) {
    auto key = it->key;
    auto remove = it;
    ++it;
    map1.erase(remove);
    EXPECT_EQ(map1.size(), size - 1);
    EXPECT_FALSE(map1.contains(key));
  }
}

TEST(map, swap) {
  map<int, int> map1;
  map<int, int> map2;
  map1.insert(1, 1);
  map1.insert(2, 2);
  map2.insert(3, 3);
  map2.insert(4, 4);
  EXPECT_EQ(map1.size(), 2);
  EXPECT_EQ(map2.size(), 2);

  map1.swap(map2);

  EXPECT_EQ(map1.size(), 2);
  EXPECT_EQ(map2.size(), 2);
  EXPECT_TRUE(map1.contains(3));
  EXPECT_TRUE(map1.contains(4));
  EXPECT_TRUE(map2.contains(1));
  EXPECT_TRUE(map2.contains(2));
}

TEST(map, merge) {
  map<int, int> map1;
  map<int, int> map2;
  map1.insert(1, 1);
  map1.insert(2, 2);
  map2.insert(3, 3);
  map2.insert(4, 4);
  EXPECT_EQ(map1.size(), 2);
  EXPECT_EQ(map2.size(), 2);

  map1.merge(map2);

  EXPECT_EQ(map1.size(), 4);
  EXPECT_EQ(map2.size(), 0);
  EXPECT_TRUE(map1.contains(1));
  EXPECT_TRUE(map1.contains(2));
  EXPECT_TRUE(map1.contains(3));
  EXPECT_TRUE(map1.contains(4));
}