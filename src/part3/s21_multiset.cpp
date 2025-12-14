#ifndef S21_MULTISET_BONUS_CPP
#define S21_MULTISET_BONUS_CPP

#include "../part2/s21_multiset.h"

namespace s21 {

template <typename Key>
template <typename... Args>
s21::vector<std::pair<typename multiset<Key>::iterator, bool>>
multiset<Key>::insert_many(Args&&... args) {
  s21::vector<std::pair<iterator, bool>> vector_;
  for (const auto& arg : {args...}) {
    vector_.push_back(std::pair<iterator, bool>{insert(arg), true});
  }
  return vector_;
}

}  // namespace s21

#endif  // S21_MULTISET_BONUS_CPP