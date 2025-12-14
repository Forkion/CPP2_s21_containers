#include "s21_main_test.h"

using s21::set;

TEST(set, insert_many) {
  set<int> set1;
  EXPECT_TRUE(set1.empty());

  auto vector_ = set1.insert_many(5, 4, 3, 3, 2, 1);
  auto it = set1.begin();
  EXPECT_EQ(set1.size(), 5);
  EXPECT_EQ(vector_.size(), 6);

  EXPECT_EQ(*vector_[0].first, 5);
  EXPECT_EQ(vector_[0].second, true);
  EXPECT_EQ(*it, 1);

  EXPECT_EQ(*vector_[1].first, 4);
  EXPECT_EQ(vector_[1].second, true);
  EXPECT_EQ(*++it, 2);

  EXPECT_EQ(*vector_[2].first, 3);
  EXPECT_EQ(vector_[2].second, true);
  EXPECT_EQ(*++it, 3);

  EXPECT_EQ(*vector_[3].first, 3);
  EXPECT_EQ(vector_[3].second, false);
  EXPECT_EQ(*++it, 4);

  EXPECT_EQ(*vector_[4].first, 2);
  EXPECT_EQ(vector_[4].second, true);
  EXPECT_EQ(*++it, 5);
}
