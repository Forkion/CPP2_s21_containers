#ifndef S21_QUEUE_BONUS_CPP
#define S21_QUEUE_BONUS_CPP

#include "../part1/s21_queue.h"

namespace s21 {

template <typename T>
template <typename... Args>
void queue<T>::insert_many_back(Args &&... args) {
  for (const auto &arg : {args...}) {
    push(arg);
  }
}

};  // namespace s21

#endif  // S21_QUEUE_BONUS_CPP