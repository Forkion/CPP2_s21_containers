#include "s21_main_test.h"

using s21::list;
using std::cout;
using std::endl;

struct int_Node {
  int _value;
  int_Node *_prev;
  int_Node *_next;
};

TEST(list, constructors) {
  // list();
  list<int> a;
  a.push_front(5);
  a.push_front(10);
  list<int>::iterator it = a.begin();
  EXPECT_EQ(*it, 10);
  *it = 11;
  EXPECT_EQ(*it, 11);
  it++;
  EXPECT_EQ(*it, 5);

  // list(size_type n);
  list<int> b(3);

  // list(initializer_list items);
  list<int> c{1, 2, 3};
  it = c.begin();
  EXPECT_EQ(*it, 1);
  it++;
  ++it;
  EXPECT_EQ(*it, 3);
  it--;
  --it;
  EXPECT_EQ(*it, 1);

  // list(list &l);
  list<int> d{c};
  it = c.begin();
  EXPECT_EQ(*it, 1);

  // list(list &&l);
  list<int> e{std::move(c)};
  it = e.begin();
  EXPECT_EQ(*it, 1);

  // list& operator=(list &l);
  d = std::move(a);
  it = d.begin();
  EXPECT_EQ(*it, 11);

  // list& operator=(list &&l);
  d = e;
  it = d.begin();
  EXPECT_EQ(*it, 1);

  list<int> q;
  EXPECT_TRUE(q.begin() == q.end());
}

TEST(list, class_element) {
  // list.front(), list.back();
  list<int> a{2, 3, 4};
  EXPECT_EQ(a.front(), 2);
  EXPECT_EQ(a.back(), 4);

  // list.empty()
  list<int> b{1, 2, 3};
  list<int> c;
  EXPECT_TRUE(!b.empty());
  EXPECT_TRUE(c.empty());

  // list.size()
  EXPECT_EQ(b.size(), 3);
  EXPECT_EQ(c.size(), 0);

  // list.max_size()
  EXPECT_EQ(b.max_size(),
            std::numeric_limits<size_t>::max() / sizeof(int_Node));
}

TEST(list, clear) {
  list<int> a{1, 2, 3};
  a.clear();
  EXPECT_TRUE(a.empty());
}

TEST(list, insert) {
  list<float> a{1.2, 2.1, 3.3};
  a.insert(a.begin(), 1.111);
  a.insert(a.begin() + 2, 2.222);
  a.insert(a.begin() + 4, 3.333);
  EXPECT_EQ(a.size(), 6);
  list<float>::iterator it = a.begin();
  it += 5;
  EXPECT_EQ(*it, float(3.3));
}

TEST(list, erase) {
  list<int> a{1, 2, 3};
  a.erase(a.begin());
  a.erase(a.begin() + 1);
  EXPECT_EQ(a.size(), 1);
  list<int>::iterator it = a.begin();
  EXPECT_EQ(*it, 2);
  list<int> b{2, 3};
  it = b.end();
  b.erase(it);
  cout << b.size() << endl;
  it = b.begin();
  EXPECT_EQ(*it, 2);
}

TEST(list, swap) {
  list<int> a{1, 2, 3};
  list<int> b{3, 2, 1};
  std::initializer_list<int> in{3, 2, 1};
  a.swap(b);
  list<int>::iterator it = a.begin();
  for (const auto &x : in) EXPECT_EQ(*it++, x);
}

TEST(list, merge) {
  list<int> a{3, 4};
  list<int> b{1, 2};
  a.merge(b);
  list<int>::iterator it = a.begin();
  for (const auto &x : {1, 2, 3, 4}) EXPECT_EQ(x, *it++);

  list<int> a1{1, 2};
  list<int> b1{3, 4};
  a1.merge(b1);
  it = a1.begin();
  for (const auto &x : {1, 2, 3, 4}) EXPECT_EQ(x, *it++);

  list<int> a2{1, 4};
  list<int> b2{2, 3};
  a2.merge(b2);
  it = a2.begin();
  for (const auto &x : {1, 2, 3, 4}) EXPECT_EQ(x, *it++);
}

TEST(list, splice) {
  list<int> a{2, 4, 6};
  list<int> b{3, 5, 7};
  list<int>::iterator it = a.begin();
  a.splice(++it, b);
  it = a.begin();
  for (const auto &x : {2, 3, 5, 7, 4, 6}) {
    EXPECT_EQ(x, *it++);
  }
  EXPECT_EQ(a.size(), 6);

  list<int> c{9, 10};
  list<int> c1{1, 2};
  c1.splice(c1.begin(), c);
  it = c1.begin();
  for (const auto &x : {9, 10, 1, 2}) {
    EXPECT_EQ(x, *it++);
  }
  EXPECT_EQ(c1.size(), 4);

  list<int> d{9, 10};
  list<int> d1{1, 2};
  d1.splice(d1.end(), d);
  it = d1.begin();
  for (const auto &x : {1, 2, 9, 10}) {
    EXPECT_EQ(x, *it++);
  }
  EXPECT_EQ(d1.size(), 4);
}

TEST(list, reverse) {
  list<int> a{1, 2, 3, 4, 5};
  a.reverse();
  list<int>::iterator it = a.begin();
  for (auto &x : {5, 4, 3, 2, 1}) EXPECT_EQ(x, *it++);
}

TEST(list, unique) {
  list<int> a{1, 2, 2, 4, 5};
  a.unique();
  list<int>::iterator it = a.begin();
  for (const auto &x : {1, 2, 4, 5}) EXPECT_EQ(x, *it++);
  EXPECT_EQ(a.size(), 4);

  list<int> b{1, 1, 1, 4};
  b.unique();
  it = b.begin();
  for (const auto &x : {1, 4}) EXPECT_EQ(x, *it++);
  EXPECT_EQ(b.size(), 2);

  list<int> c{4, 1, 1, 1};
  c.unique();
  it = c.begin();
  for (const auto &x : {4, 1}) EXPECT_EQ(x, *it++);
  EXPECT_EQ(c.size(), 2);
}

TEST(list, sort) {
  list<int> a{1, 3, 5, 7, 6, 4, 0};
  a.sort();
  list<int>::iterator it = a.begin();
  for (const auto &x : {0, 1, 3, 4, 5, 6, 7}) EXPECT_EQ(x, *it++);

  list<int> b{611, 325, 31,  867, 12,  -7,  845, 703, 177, 739,
              873, 176, 116, 770, 242, 646, 674, 457, 743, 743};
  b.sort();
  it = b.begin();
  for (const auto &x : {-7,  12,  31,  116, 176, 177, 242, 325, 457, 611,
                        646, 674, 703, 739, 743, 743, 770, 845, 867, 873})
    EXPECT_EQ(x, *it++);
}

TEST(list, insert2) {
  list<int> a{2};
  list<int> b{2};
  a.insert(a.begin(), 1);
  b.insert(b.end(), 1);
  list<int>::iterator it_a = a.begin();
  list<int>::iterator it_b = b.begin();
  for (auto x : {1, 2}) {
    EXPECT_EQ(x, *it_a++);
    EXPECT_EQ(x, *it_b++);
  }
}

TEST(list, insert3) {
  list<int> a{2, 3};
  list<int> b{a};
  list<int> c{a};

  a.insert(a.begin(), 1);
  b.insert(b.begin() + 1, 1);
  c.insert(c.begin() + 2, 1);

  list<int>::iterator it = a.begin();
  for (auto x : {1, 2, 3}) EXPECT_EQ(x, *it++);

  it = b.begin();
  for (auto x : {2, 1, 3}) EXPECT_EQ(x, *it++);

  it = c.begin();
  for (auto x : {2, 3, 1}) EXPECT_EQ(x, *it++);
}

TEST(list, insert4) {
  list<int> a({1, 2, 3});
  EXPECT_EQ(a.size(), 3);

  a.insert(a.begin(), 4);
  EXPECT_EQ(*a.begin(), 4);

  a.insert(++a.begin(), 5);

  auto it = a.begin();
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 1);

  it = a.insert(++it, 6);
  EXPECT_EQ(*it, 6);
  EXPECT_EQ(*++it, 2);

  it = a.insert(++it, 7);
  EXPECT_EQ(*++it, 3);

  EXPECT_EQ(a.size(), 7);
  it = a.begin();
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(*++it, 5);
  EXPECT_EQ(*++it, 1);
  EXPECT_EQ(*++it, 6);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 7);
  EXPECT_EQ(*++it, 3);
}

TEST(list, insert5) {
  list<int> a;
  EXPECT_EQ(a.size(), 0);

  a.insert(a.begin(), 1);
  a.insert(a.begin(), 2);
  a.insert(a.begin(), 3);

  EXPECT_EQ(a.size(), 3);
  auto it = a.begin();
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(*++it, 2);
  EXPECT_EQ(*++it, 1);
}

TEST(list, pop_back) {
  list<int> a{1, 2};
  list<int> b{1, 2};

  a.pop_back();
  EXPECT_EQ(*(a.begin()), 1);
  a.pop_back();
  EXPECT_THROW(a.pop_back(), std::domain_error);
}

TEST(list, pop_front) {
  list<int> a{1, 2};
  list<int> b{1, 2};

  a.pop_front();
  EXPECT_EQ(*(a.begin()), 2);
  a.pop_front();
  EXPECT_THROW(a.pop_front(), std::domain_error);
}

TEST(list, iterator) {
  list<int> a{1, 2};
  list<int>::iterator it = a.begin();
  it += 5;
  EXPECT_EQ(*(--it), 2);
  it = a.end();
  EXPECT_THROW(*it, std::out_of_range);
  it = a.end();
  it--;
  EXPECT_EQ(*it, 2);
}
