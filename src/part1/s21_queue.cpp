#ifndef S21_QUEUE_CPP
#define S21_QUEUE_CPP

#include "s21_queue.h"

namespace s21 {

template <typename T>
queue<T>::queue() : front_(nullptr), back_(nullptr), size_(0) {}

template <typename T>
queue<T>::queue(std::initializer_list<value_type> const &items)
    : front_(nullptr), back_(nullptr), size_(0) {
  for (const auto &item : items) {
    push(item);
  }
}

template <typename T>
queue<T>::queue(const queue &q) : front_(nullptr), back_(nullptr), size_(0) {
  Node *current = q.front_;
  while (current != nullptr) {
    push(current->value_);
    current = current->next_;
  }
}

template <typename T>
queue<T>::queue(queue &&q) : front_(q.front_), back_(q.back_), size_(q.size_) {
  q.front_ = nullptr;
  q.back_ = nullptr;
  q.size_ = 0;
}

template <typename T>
queue<T>::~queue() {
  while (!empty()) pop();
}

template <typename T>
queue<T> &queue<T>::operator=(queue &&q) {
  if (this != &q) {
    while (!empty()) pop();

    front_ = q.front_;
    back_ = q.back_;
    size_ = q.size_;

    q.front_ = nullptr;
    q.back_ = nullptr;
    q.size_ = 0;
  }
  return *this;
}

template <typename T>
typename queue<T>::const_reference queue<T>::front() {
  if (empty()) {
    throw std::out_of_range("Queue is empty");
  }
  return front_->value_;
}

template <typename T>
typename queue<T>::const_reference queue<T>::back() {
  if (empty()) {
    throw std::out_of_range("Queue is empty");
  }
  return back_->value_;
}

template <typename T>
bool queue<T>::empty() {
  return (front_ == nullptr && back_ == nullptr && size_ == 0);
}

template <typename T>
typename queue<T>::size_type queue<T>::size() {
  return size_;
}

template <typename T>
void queue<T>::push(const_reference value) {
  Node *newNode = new Node(value);
  if (empty()) {
    front_ = newNode;
  } else {
    back_->next_ = newNode;
  }
  back_ = newNode;
  size_++;
}

template <typename T>
void queue<T>::pop() {
  if (empty()) {
    throw std::out_of_range("Queue is empty");
  }
  Node *temp = front_;
  front_ = front_->next_;
  delete temp;
  size_--;
  if (front_ == nullptr) {
    back_ = nullptr;
  }
}

template <typename T>
void queue<T>::swap(queue &other) {
  Node *tempFront = front_;
  front_ = other.front_;
  other.front_ = tempFront;

  Node *tempBack = back_;
  back_ = other.back_;
  other.back_ = tempBack;

  size_type tempSize = size_;
  size_ = other.size_;
  other.size_ = tempSize;
}

};  // namespace s21

#endif  // S21_QUEUE_CPP