#ifndef S21_LIST_BONUS_CPP
#define S21_LIST_BONUS_CPP

#include "../part1/s21_list.h"

namespace s21 {

template <typename T>
template <typename... Args>
typename list<T>::iterator list<T>::insert_many(const_iterator pos,
                                                Args &&... args) {
  Node *first_node(nullptr);
  bool first = true;

  for (const auto &arg : {args...}) {
    if (first) {
      auto it = insert(pos, arg);
      first_node = it._iter;
    } else {
      insert(pos, arg);
    }
    first = false;
  }

  return iterator(first_node);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args &&... args) {
  insert_many(end(), args...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args &&... args) {
  insert_many(begin(), args...);
}

}  // namespace s21

#endif  // S21_LIST_BONUS_CPP