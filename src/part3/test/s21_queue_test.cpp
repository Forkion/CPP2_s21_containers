#include "s21_main_test.h"

using s21::queue;

TEST(queue, insert_many) {
  queue<int> int_queue;
  EXPECT_TRUE(int_queue.empty());

  int_queue.insert_many_back(3, 2, 1, 3, 5);
  EXPECT_EQ(int_queue.size(), 5);
  EXPECT_EQ(int_queue.back(), 5);
  EXPECT_EQ(int_queue.front(), 3);
}
