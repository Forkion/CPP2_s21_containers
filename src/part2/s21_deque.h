#ifndef S21_DEQUE_H
#define S21_DEQUE_H

#include "../s21_containers.h"

namespace s21 {

template <typename T>
class deque : public queue<T> {
 public:
  deque() : current_(nullptr) {}
  deque(std::initializer_list<T> const& items)
      : queue<T>(items), current_(nullptr) {
    begin();
  }

  deque& operator++();
  deque& operator--();
  const T& operator*() const;

  deque& begin();
  deque& end();
  bool is_end() const;
  bool is_begin() const;

  void pop();

 private:
  using Node = typename queue<T>::Node;
  Node* current_;
};

}  // namespace s21

#include "s21_deque.cpp"

#endif  // S21_DEQUE_H