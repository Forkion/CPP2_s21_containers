#ifndef S21_QUEUE_H
#define S21_QUEUE_H

#include "../s21_containers.h"

namespace s21 {
template <typename T>
class queue {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

  queue();
  queue(std::initializer_list<value_type> const &items);
  queue(const queue &q);
  queue(queue &&q);
  ~queue();
  queue &operator=(queue &&q);

  const_reference front();
  const_reference back();

  bool empty();
  size_type size();

  void push(const_reference value);
  void pop();
  void swap(queue &other);

  template <typename... Args>
  void insert_many_back(Args &&... args);

 protected:
  struct Node {
    value_type value_;
    Node *next_;
    Node(const_reference value) : value_(value), next_(nullptr) {}
  };

  Node *front_;
  Node *back_;
  size_type size_;
};
};  // namespace s21

#include "../part3/s21_queue.cpp"
#include "s21_queue.cpp"

#endif  // S21_QUEUE_H
