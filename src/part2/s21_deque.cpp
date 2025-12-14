#ifndef S21_DEQUE_CPP
#define S21_DEQUE_CPP

#include "s21_deque.h"

namespace s21 {

template <typename T>
deque<T>& deque<T>::operator++() {
  if (current_ && current_->next_) {
    current_ = current_->next_;
  }
  return *this;
}

template <typename T>
deque<T>& deque<T>::operator--() {
  if (current_ && current_ != this->front_) {
    Node* temp = this->front_;
    while (temp && temp->next_ != current_) {
      temp = temp->next_;
    }

    if (temp) {
      current_ = temp;
    }
  }
  return *this;
}

template <typename T>
const T& deque<T>::operator*() const {
  if (!current_) {
    throw std::out_of_range("Current is not set.");
  }
  return current_->value_;
}

template <typename T>
deque<T>& deque<T>::begin() {
  current_ = this->front_;
  return *this;
}

template <typename T>
deque<T>& deque<T>::end() {
  current_ = this->back_;
  return *this;
}

template <typename T>
bool deque<T>::is_end() const {
  return current_ == nullptr || current_->next_ == nullptr;
}

template <typename T>
bool deque<T>::is_begin() const {
  return current_ == this->front_;
}

template <typename T>
void deque<T>::pop() {
  queue<T>::pop();
  current_ = nullptr;
}

}  // namespace s21

#endif  // S21_DEQUE_CPP