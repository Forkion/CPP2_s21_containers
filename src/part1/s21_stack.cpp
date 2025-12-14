#ifndef S21_STACK_CPP
#define S21_STACK_CPP

#include "s21_stack.h"

namespace s21 {
template <typename T>
stack<T>::stack() : top_(nullptr), size_(0) {}

template <typename T>
stack<T>::stack(std::initializer_list<value_type> const &items)
    : top_(nullptr), size_(0) {
  for (const auto &item : items) {
    push(item);
  }
}

template <typename T>
stack<T>::stack(const stack &s) : top_(nullptr), size_(0) {
  Node *current = s.top_;
  while (current != nullptr) {
    push(current->value_);
    current = current->next_;
  }
}

template <typename T>
stack<T>::stack(stack &&s) : top_(s.top_), size_(s.size_) {
  s.top_ = nullptr;
  s.size_ = 0;
}

template <typename T>
stack<T>::~stack() {
  while (!empty()) pop();
}

template <typename T>
stack<T> stack<T>::operator=(stack &&s) {
  if (this != &s) {
    while (!empty()) pop();

    top_ = s.top_;
    size_ = s.size_;

    s.top_ = nullptr;
    s.size_ = 0;
  }
  return *this;
}

template <typename T>
typename stack<T>::const_reference stack<T>::top() {
  if (empty()) {
    throw std::out_of_range("Stack is empty");
  }
  return top_->value_;
}

template <typename T>
bool stack<T>::empty() {
  return (top_ == nullptr && size_ == 0);
}

template <typename T>
typename stack<T>::size_type stack<T>::size() {
  return size_;
}

template <typename T>
void stack<T>::push(const_reference value) {
  Node *newNode = new Node(value);
  newNode->next_ = top_;
  top_ = newNode;
  size_++;
}

template <typename T>
void stack<T>::pop() {
  if (empty()) {
    throw std::out_of_range("Stack is empty");
  }
  Node *temp = top_;
  top_ = top_->next_;
  delete temp;
  size_--;
}

template <typename T>
void stack<T>::swap(stack &other) {
  Node *tempTop = top_;
  top_ = other.top_;
  other.top_ = tempTop;

  size_type tempSize = size_;
  size_ = other.size_;
  other.size_ = tempSize;
}

}  // namespace s21

#endif  // S21_STACK_CPP