#include "s21_main_test.h"

using s21::stack;

TEST(stack, insert_many) {
  stack<int> stack1;
  EXPECT_TRUE(stack1.empty());

  stack1.insert_many_back(1, 2, 3, 4, 5);
  EXPECT_EQ(stack1.size(), 5);
  EXPECT_EQ(stack1.top(), 5);

  stack1.pop();
  EXPECT_EQ(stack1.top(), 4);
  stack1.pop();
  EXPECT_EQ(stack1.top(), 3);
}
