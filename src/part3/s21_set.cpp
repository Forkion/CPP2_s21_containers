#ifndef S21_SET_BONUS_CPP
#define S21_SET_BONUS_CPP

#include "../part1/s21_set.h"

namespace s21 {

template <typename Key>
template <typename... Args>
s21::vector<std::pair<typename set<Key>::iterator, bool>> set<Key>::insert_many(
    Args&&... args) {
  s21::vector<std::pair<iterator, bool>> vector_;
  for (const auto& arg : {args...}) {
    vector_.push_back(insert(arg));
  }
  return vector_;
}

};  // namespace s21

#endif  // S21_SET_BONUS_CPP