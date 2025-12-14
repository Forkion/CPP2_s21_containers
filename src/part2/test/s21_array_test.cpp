#include "s21_main_test.h"

using s21::array;

TEST(array, constructor_empty) {
  array<int, 0> array1;
  EXPECT_TRUE(array1.empty());
}

TEST(array, constructor_initializer_list) {
  array<int, 4> array1({1, 2, 2, 3});
  EXPECT_FALSE(array1.empty());

  EXPECT_EQ(array1[0], 1);
  EXPECT_EQ(array1[1], 2);
  EXPECT_EQ(array1[2], 2);
  EXPECT_EQ(array1[3], 3);
}

TEST(array, constructor_copy) {
  array<int, 4> array1({1, 2, 2, 3});
  array<int, 4> array2 = array1;

  EXPECT_EQ(array2[0], 1);
  EXPECT_EQ(array2[1], 2);
  EXPECT_EQ(array2[2], 2);
  EXPECT_EQ(array2[3], 3);

  array1[0] = 5;
  EXPECT_EQ(array1[0], 5);
  EXPECT_EQ(array2[0], 1);
}

TEST(array, constructor_move) {
  array<int, 4> array1({1, 2, 2, 3});
  array<int, 4> array2 = std::move(array1);

  EXPECT_EQ(array2[0], 1);
  EXPECT_EQ(array2[1], 2);
  EXPECT_EQ(array2[2], 2);
  EXPECT_EQ(array2[3], 3);

  EXPECT_EQ(array1.size(), 0);
  EXPECT_EQ(array1[0], 1);
}

TEST(array, operator_assignment) {
  array<int, 4> array1({1, 2, 2, 3});

  array<int, 4> array2;
  array2 = std::move(array1);

  EXPECT_EQ(array2[0], 1);
  EXPECT_EQ(array2[1], 2);
  EXPECT_EQ(array2[2], 2);
  EXPECT_EQ(array2[3], 3);
}

TEST(array, at) {
  array<int, 4> array1({1, 2, 2, 3});

  EXPECT_EQ(array1.at(0), 1);
  EXPECT_EQ(array1.at(1), 2);
  EXPECT_EQ(array1.at(2), 2);
  EXPECT_EQ(array1.at(3), 3);
  EXPECT_THROW(array1.at(4), std::out_of_range);
}

TEST(array, braces) {
  array<int, 4> array1({1, 2, 2, 3});

  EXPECT_EQ(array1[0], 1);
  EXPECT_EQ(array1[1], 2);
  EXPECT_EQ(array1[2], 2);
  EXPECT_EQ(array1[3], 3);
}

TEST(array, front) {
  array<int, 4> array1({1, 2, 2, 3});

  EXPECT_EQ(array1.front(), 1);
}

TEST(array, back) {
  array<int, 4> array1({1, 2, 2, 3});

  EXPECT_EQ(array1.back(), 3);
}

TEST(array, data) {
  array<int, 4> array1({1, 2, 2, 3});

  int* arr1 = array1.data();
  EXPECT_EQ(*arr1, 1);
  EXPECT_EQ(*(++arr1), 2);
}

TEST(array, begin) {
  array<int, 4> array1({1, 2, 2, 3});

  int* arr1 = array1.begin();
  EXPECT_EQ(*arr1, 1);
  EXPECT_EQ(*(++arr1), 2);
}

TEST(array, end) {
  array<int, 4> array1({1, 2, 2, 3});

  int* arr1 = array1.end();
  EXPECT_EQ(*arr1, 3);
  EXPECT_EQ(*(--arr1), 2);
}

TEST(array, empty) {
  array<int, 4> array1({1, 2, 2, 3});
  array<int, 0> array2;

  EXPECT_FALSE(array1.empty());
  EXPECT_TRUE(array2.empty());
}

TEST(array, size) {
  array<int, 4> array1({1, 2, 2, 3});
  array<int, 0> array2;

  EXPECT_EQ(array1.size(), 4);
  EXPECT_EQ(array2.size(), 0);
}

TEST(array, max_size) {
  array<int, 4> array1({1, 2, 2, 3});
  array<int, 0> array2;

  EXPECT_EQ(array1.max_size(), 4);
  EXPECT_EQ(array2.max_size(), 0);
}

TEST(array, swap) {
  array<int, 4> array1({1, 2, 2, 3});
  array<int, 4> array2({0, 0, 0, 0});
  array<int, 4> array3({1, 2, 2, 3});

  array1.swap(array2);

  for (size_t i = 0; i < array1.size(); i++) {
    EXPECT_EQ(array1[i], 0);
    EXPECT_EQ(array2[i], array3[i]);
  }
}

TEST(array, fill) {
  array<int, 4> array1({0, 0, 0, 0});

  array1.fill(3);

  for (size_t i = 0; i < array1.size(); i++) {
    EXPECT_EQ(array1[i], 3);
  }
}