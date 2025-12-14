#include "s21_main_test.h"

using s21::stack;

TEST(stack, constructor_default) {
  stack<int> int_stack;

  EXPECT_TRUE(int_stack.empty());
}

TEST(stack, constructor_initializer_list_1) {
  stack<int> int_stack = {1, 1, 1};

  EXPECT_EQ(int_stack.size(), 3);
}

TEST(stack, constructor_initializer_list_2) {
  stack<int> int_stack = stack({1, 2, 3, 4, 5});

  EXPECT_EQ(int_stack.size(), 5);
}

TEST(stack, constructor_copy) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  stack<int> int_stack2(int_stack1);

  EXPECT_EQ(int_stack2.size(), 5);
}

TEST(stack, constructor_move) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  stack<int> int_stack2(std::move(int_stack1));

  EXPECT_EQ(int_stack2.size(), 5);
  EXPECT_TRUE(int_stack1.empty());
}

TEST(stack, constructor_equall) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  stack<int> int_stack2;
  int_stack2 = std::move(int_stack1);

  EXPECT_EQ(int_stack2.size(), 5);
  EXPECT_TRUE(int_stack1.empty());
}

TEST(stack, top) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};

  EXPECT_EQ(int_stack1.top(), 5);
}

TEST(stack, top_exception) {
  stack<int> int_stack1;

  EXPECT_THROW(int_stack1.top(), std::out_of_range);
}

TEST(stack, empty) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  stack<int> int_stack2;

  EXPECT_FALSE(int_stack1.empty());
  EXPECT_TRUE(int_stack2.empty());
}

TEST(stack, size) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  stack<int> int_stack2;

  EXPECT_EQ(int_stack1.size(), 5);
  EXPECT_EQ(int_stack2.size(), 0);
}

TEST(stack, push_1) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  int_stack1.push(9);

  EXPECT_EQ(int_stack1.size(), 6);
  EXPECT_EQ(int_stack1.top(), 9);
}

TEST(stack, push_2) {
  stack<int> int_stack1;
  int_stack1.push(9);

  EXPECT_EQ(int_stack1.top(), 9);
  EXPECT_EQ(int_stack1.size(), 1);
}

TEST(stack, pop) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};

  int_stack1.pop();
  EXPECT_EQ(int_stack1.top(), 4);

  int_stack1.pop();
  EXPECT_EQ(int_stack1.top(), 3);

  int_stack1.pop();
  EXPECT_EQ(int_stack1.top(), 2);

  int_stack1.pop();
  EXPECT_EQ(int_stack1.top(), 1);

  int_stack1.pop();
  EXPECT_THROW(int_stack1.top(), std::out_of_range);
}

TEST(stack, pop_exception) {
  stack<int> int_stack1;

  EXPECT_THROW(int_stack1.pop(), std::out_of_range);
}

TEST(stack, swap) {
  stack<int> int_stack1 = {1, 2, 3, 4, 5};
  stack<int> int_stack2;

  int_stack1.swap(int_stack2);

  EXPECT_TRUE(int_stack1.empty());
  EXPECT_FALSE(int_stack2.empty());
}