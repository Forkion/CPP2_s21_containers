#include "s21_main_test.h"
// #include <list>

using s21::vector;
using std::cout;
using std::endl;

TEST(vector, constructors) {
  vector<int> a;

  vector<int> b(5);

  vector<int> c(b);

  const int *f = c.ptr_arr();
  vector<int> d(std::move(c));
  EXPECT_TRUE(f == d.ptr_arr());

  vector<int> e = std::move(d);
  EXPECT_TRUE(f == e.ptr_arr());
  int i = 1;
  for (auto &x : e) x = i++;
  EXPECT_EQ(e[4], 5);

  vector<int> g{11, 2, 3, 4, 5};
  EXPECT_TRUE(g[4] = 5);

  vector<int> h{1, 2, 3, 4, 5};
  vector<int> j;
  j = std::move(h);
  EXPECT_TRUE(j[4] = 5);
}

TEST(vector, acess_to_element) {
  vector<int> a{1, 2, 3};
  vector<int> c;

  // at
  EXPECT_THROW(a.at(4), std::out_of_range);
  EXPECT_EQ(a.at(2), 3);

  // []
  a[2] = 4;
  EXPECT_EQ(a[2], 4);
  EXPECT_THROW(c[4], std::domain_error);
  EXPECT_THROW(a[5], std::out_of_range);

  // front
  EXPECT_EQ(a.front(), 1);
  EXPECT_THROW(c.front(), std::domain_error);

  // back
  EXPECT_EQ(a.back(), 4);
  EXPECT_THROW(c.back(), std::domain_error);

  // data
  int *b = a.data();
  *(b + 1) = 5;
  EXPECT_EQ(b[1], 5);
  EXPECT_THROW(c.data(), std::domain_error);
}

TEST(vector, iterators) {
  vector<int> a{1, 2, 3, 4, 5, 6};

  // begin, end
  EXPECT_EQ(a.begin(), a.data());
  EXPECT_EQ(a.end(), a.data() + 6);

  std::initializer_list<int> it{1, 2, 3, 4, 5, 6};
  int i = 0;
  for (auto &x : it) {
    EXPECT_EQ(a[i++], x);
  }

  // begin, end
  vector<int> b;
  EXPECT_THROW(b.begin(), std::domain_error);
  EXPECT_THROW(b.end(), std::domain_error);
}

TEST(vector, insert) {
  vector<int> v({1, 2, 3});
  EXPECT_EQ(v.size(), 3);

  auto it = v.insert(v.begin(), 4);
  EXPECT_EQ(v[0], 4);
  EXPECT_EQ(v[1], 1);
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(*++it, 1);

  v.insert(v.end(), 5);
  EXPECT_EQ(v[4], 5);

  v.insert(v.data() + 2, 6);
  EXPECT_EQ(v[2], 6);

  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(v[0], 4);
  EXPECT_EQ(v[1], 1);
  EXPECT_EQ(v[2], 6);
  EXPECT_EQ(v[3], 2);
  EXPECT_EQ(v[4], 3);
  EXPECT_EQ(v[5], 5);
}

TEST(vector, filling_container) {
  vector<int> a;
  vector<int> b{1, 2, 3};

  // empty
  EXPECT_TRUE(a.empty());
  EXPECT_TRUE(!b.empty());

  // size
  EXPECT_EQ(a.size(), 0);
  EXPECT_EQ(b.size(), 3);

  // reserve
  a.reserve(5);
  b.reserve(6);
  EXPECT_EQ(a.capacity(), 5);
  EXPECT_EQ(b.capacity(), 6);

  // shrink_to_fit
  a.shrink_to_fit();
  b.shrink_to_fit();
  EXPECT_EQ(a.capacity(), 0);
  EXPECT_EQ(b.capacity(), 3);

  // max_size
  EXPECT_EQ(a.max_size(), std::numeric_limits<size_t>::max() / sizeof(int));
}

TEST(vector, change_container) {
  vector<int> a{1, 2, 3, 4, 5};

  // clear
  a.clear();
  for (auto &x : a) EXPECT_EQ(x, 0);

  // push_back
  vector<int> b;
  b.push_back(1);
  EXPECT_EQ(b[0], 1);
  EXPECT_EQ(b.size(), 1);
  EXPECT_EQ(b.capacity(), 1);
  b.push_back(2);
  EXPECT_EQ(b[1], 2);
  EXPECT_EQ(b.size(), 2);
  EXPECT_EQ(b.capacity(), 2);
  b.push_back(3);
  EXPECT_EQ(b[2], 3);
  EXPECT_EQ(b.size(), 3);
  EXPECT_EQ(b.capacity(), 4);

  // pop_back
  b.pop_back();
  EXPECT_EQ(b[1], 2);
  EXPECT_EQ(b.size(), 2);
  EXPECT_EQ(b.capacity(), 4);
  b.pop_back();
  EXPECT_EQ(b[0], 1);
  EXPECT_EQ(b.size(), 1);
  EXPECT_EQ(b.capacity(), 4);
  b.pop_back();
  EXPECT_EQ(b[0], 0);
  EXPECT_EQ(b.size(), 0);
  EXPECT_EQ(b.capacity(), 4);
  EXPECT_THROW(b.pop_back(), std::out_of_range);

  // // swap
  vector<int> c{1, 3};
  vector<int> d{3, 1};
  c.swap(d);
  EXPECT_EQ(c[0], 3);
  EXPECT_EQ(d[0], 1);
  c.swap(d);

  // erase
  c.erase(c.begin() + 1);
  EXPECT_EQ(c.size(), 1);
  c.erase(c.begin());
  EXPECT_EQ(c.size(), 0);
  EXPECT_THROW(c.erase(c.begin()), std::out_of_range);

  // insert
  d.insert(d.begin() + 2, 9);
  EXPECT_EQ(d.size(), 3);
  EXPECT_EQ(d.capacity(), 4);
  d.insert(d.begin() + 2, 6);
  EXPECT_EQ(d.size(), 4);
  EXPECT_EQ(d.capacity(), 4);
  EXPECT_THROW(d.insert(d.begin() - 1, 111111), std::out_of_range);
  EXPECT_THROW(d.insert(d.begin() + 6, 111111), std::out_of_range);
}
