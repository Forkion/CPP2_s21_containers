#include "s21_main_test.h"

using s21::deque;

TEST(deque, constructor_empty) {
  deque<int> d;
  EXPECT_TRUE(d.empty());
}

TEST(deque, constructor_initializer_list) {
  deque<int> d({1, 2, 3});
  EXPECT_EQ(d.size(), 3);
}

TEST(deque, operators) {
  deque<int> d({1, 2, 3});
  EXPECT_EQ(*d, 1);
  EXPECT_EQ(*++d, 2);
  EXPECT_EQ(*--d, 1);
  EXPECT_EQ(*--d, 1);
  ++d;
  ++d;
  EXPECT_EQ(*--d, 2);
}

TEST(deque, begin) {
  deque<int> d({1, 2, 3, 4, 5});
  ++d;
  ++d;
  d.begin();
  EXPECT_EQ(*d, 1);
}

TEST(deque, end) {
  deque<int> d({1, 2, 3, 4, 5});
  d.end();
  EXPECT_EQ(*d, 5);
}

TEST(deque, is_end) {
  deque<int> d({1, 2, 3});
  EXPECT_FALSE(d.is_end());
  ++d;
  ++d;
  EXPECT_TRUE(d.is_end());
}

TEST(deque, is_begin) {
  deque<int> d({1, 2, 3});
  EXPECT_TRUE(d.is_begin());
  ++d;
  EXPECT_FALSE(d.is_begin());
}

TEST(deque, pop) {
  deque<int> d({1, 2, 3});
  d.pop();
  EXPECT_THROW(*d, std::out_of_range);
  EXPECT_EQ(d.back(), 3);
  d.begin();
  EXPECT_EQ(*d, 2);
}