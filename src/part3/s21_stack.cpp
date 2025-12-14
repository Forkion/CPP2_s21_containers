#ifndef S21_STACK_BONUS_CPP
#define S21_STACK_BONUS_CPP

#include "../part1/s21_stack.h"

namespace s21 {

template <typename T>
template <typename... Args>
void stack<T>::insert_many_back(Args &&... args) {
  for (const auto &arg : {args...}) {
    push(arg);
  }
}

}  // namespace s21

#endif  // S21_STACK_BONUS_CPP