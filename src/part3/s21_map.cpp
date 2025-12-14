#ifndef S21_MAP_BONUS_CPP
#define S21_MAP_BONUS_CPP

#include "../part1/s21_map.h"

namespace s21 {

template <typename Key, typename T>
template <typename... Args>
s21::vector<std::pair<typename map<Key, T>::iterator, bool>>
map<Key, T>::insert_many(Args&&... args) {
  s21::vector<std::pair<iterator, bool>> vector_;
  for (const auto& arg : {args...}) {
    vector_.push_back(insert(arg));
  }
  return vector_;
}

}  // namespace s21

#endif  // S21_MAP_BONUS_CPP