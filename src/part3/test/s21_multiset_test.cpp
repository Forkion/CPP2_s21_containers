#include "s21_main_test.h"

using s21::multiset;

TEST(multiset, insert_many) {
  multiset<int> ms;
  EXPECT_TRUE(ms.empty());

  auto vector_ = ms.insert_many(1, 2, 3, 3, 4);
  EXPECT_EQ(ms.size(), 5);
  EXPECT_EQ(vector_.size(), 5);

  EXPECT_EQ(*vector_[0].first, 1);
  EXPECT_EQ(vector_[0].second, true);

  EXPECT_EQ(*vector_[1].first, 2);
  EXPECT_EQ(vector_[1].second, true);

  EXPECT_EQ(*vector_[2].first, 3);
  EXPECT_EQ(vector_[2].second, true);

  EXPECT_EQ(*vector_[3].first, 3);
  EXPECT_EQ(vector_[3].second, true);

  EXPECT_EQ(*vector_[4].first, 4);
  EXPECT_EQ(vector_[4].second, true);
}
