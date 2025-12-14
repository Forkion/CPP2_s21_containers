#include "s21_main_test.h"

using s21::queue;

TEST(queue, constructor_default) {
  queue<int> int_queue;

  EXPECT_TRUE(int_queue.empty());
}

TEST(queue, constructor_initializer_list_1) {
  queue<int> int_queue = {1, 1, 1};

  EXPECT_EQ(int_queue.size(), 3);
}

TEST(queue, constructor_initializer_list_2) {
  queue<int> int_queue = queue({1, 2, 3, 4, 5});

  EXPECT_EQ(int_queue.size(), 5);
}

TEST(queue, constructor_copy) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  queue<int> int_queue2(int_queue1);

  EXPECT_EQ(int_queue2.size(), 5);
}

TEST(queue, constructor_move) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  queue<int> int_queue2(std::move(int_queue1));

  EXPECT_EQ(int_queue2.size(), 5);
  EXPECT_TRUE(int_queue1.empty());
}

TEST(queue, constructor_equall) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  queue<int> int_queue2;
  int_queue2 = std::move(int_queue1);

  EXPECT_EQ(int_queue2.size(), 5);
  EXPECT_TRUE(int_queue1.empty());
}

TEST(queue, front) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};

  EXPECT_EQ(int_queue1.front(), 1);
}

TEST(queue, front_exception) {
  queue<int> int_queue1;

  EXPECT_THROW(int_queue1.front(), std::out_of_range);
}

TEST(queue, back) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};

  EXPECT_EQ(int_queue1.back(), 5);
}

TEST(queue, back_exception) {
  queue<int> int_queue1;

  EXPECT_THROW(int_queue1.back(), std::out_of_range);
}

TEST(queue, empty) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  queue<int> int_queue2;

  EXPECT_FALSE(int_queue1.empty());
  EXPECT_TRUE(int_queue2.empty());
}

TEST(queue, size) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  queue<int> int_queue2;

  EXPECT_EQ(int_queue1.size(), 5);
  EXPECT_EQ(int_queue2.size(), 0);
}

TEST(queue, push_1) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  int_queue1.push(9);

  EXPECT_EQ(int_queue1.size(), 6);
  EXPECT_EQ(int_queue1.back(), 9);
}

TEST(queue, push_2) {
  queue<int> int_queue1;
  int_queue1.push(9);

  EXPECT_EQ(int_queue1.front(), 9);
  EXPECT_EQ(int_queue1.back(), 9);
  EXPECT_EQ(int_queue1.size(), 1);
}

TEST(queue, pop) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  int_queue1.pop();

  EXPECT_EQ(int_queue1.front(), 2);
  EXPECT_EQ(int_queue1.back(), 5);
  int_queue1.pop();
  EXPECT_EQ(int_queue1.front(), 3);
  int_queue1.pop();
  EXPECT_EQ(int_queue1.front(), 4);
  int_queue1.pop();
  EXPECT_EQ(int_queue1.front(), 5);
  int_queue1.pop();
  EXPECT_THROW(int_queue1.front(), std::out_of_range);
}

TEST(queue, pop_exception) {
  queue<int> int_queue1;

  EXPECT_THROW(int_queue1.pop(), std::out_of_range);
}

TEST(queue, swap) {
  queue<int> int_queue1 = {1, 2, 3, 4, 5};
  queue<int> int_queue2;

  int_queue1.swap(int_queue2);

  EXPECT_TRUE(int_queue1.empty());
  EXPECT_FALSE(int_queue2.empty());
}
