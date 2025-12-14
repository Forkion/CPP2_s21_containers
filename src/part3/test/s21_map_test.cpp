#include "s21_main_test.h"

using s21::map;

TEST(map, insert_many) {
  map<int, int> map1;
  EXPECT_TRUE(map1.empty());

  auto vector_ =
      map1.insert_many(std::pair<int, int>{1, 2}, std::pair<int, int>{3, 4},
                       std::pair<int, int>{5, 6}, std::pair<int, int>{3, 5});
  EXPECT_EQ(map1.size(), 3);
  EXPECT_EQ(vector_.size(), 4);

  EXPECT_EQ(vector_[0].first->key, 1);
  EXPECT_EQ(vector_[0].first->value, 2);
  EXPECT_EQ(vector_[0].second, true);

  EXPECT_EQ(vector_[1].first->key, 3);
  EXPECT_EQ(vector_[1].first->value, 4);
  EXPECT_EQ(vector_[1].second, true);

  EXPECT_EQ(vector_[2].first->key, 5);
  EXPECT_EQ(vector_[2].first->value, 6);
  EXPECT_EQ(vector_[2].second, true);

  EXPECT_EQ(vector_[3].first->key, 3);
  EXPECT_EQ(vector_[3].first->value, 4);
  EXPECT_EQ(vector_[3].second, false);
}
