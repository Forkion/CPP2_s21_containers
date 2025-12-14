#include <cstring>

#include "s21_main_test.h"

using s21::set;
using std::cout;
using std::endl;

TEST(set, constructors) {
  set<int> a;
  set<int> b{1, 6, 2, 5, 3, 4};
  set<int>::iterator it = b.begin();
  for (int i = 0; i < 6; ++i) {
    EXPECT_EQ(i + 1, it->key);
    ++it;
  }
}
