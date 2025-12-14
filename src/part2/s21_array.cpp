#ifndef S21_ARRAY_CPP
#define S21_ARRAY_CPP

#include "s21_array.h"

namespace s21 {

template <typename T, size_t S>
array<T, S>::array(std::initializer_list<value_type> const &items) {
  size_t i = 0;
  for (const auto &item : items) {
    array_[i++] = item;
  }
}

template <typename T, size_t S>
array<T, S>::array(const array &a) {
  std::copy(a.array_, a.array_ + S, array_);
}

template <typename T, size_t S>
array<T, S>::array(array &&a) {
  std::move(a.array_, a.array_ + S, array_);
  a.size_ = 0;
}

template <typename T, size_t S>
array<T, S> &array<T, S>::operator=(array &&a) {
  if (this != &a) {
    std::swap(array_, a.array_);
    std::swap(size_, a.size_);
  }
  return *this;
}

template <typename T, size_t S>
typename array<T, S>::reference array<T, S>::at(size_type pos) {
  if (pos >= size_) {
    throw std::out_of_range("index out of bounds");
  }
  return array_[pos];
}

template <typename T, size_t N>
typename array<T, N>::reference array<T, N>::operator[](size_type pos) {
  return array_[pos];
}

template <typename T, size_t S>
typename array<T, S>::const_reference array<T, S>::front() {
  return array_[0];
}

template <typename T, size_t S>
typename array<T, S>::const_reference array<T, S>::back() {
  return array_[size_ - 1];
}

template <typename T, size_t S>
typename array<T, S>::iterator array<T, S>::data() {
  return array_;
}

template <typename T, size_t S>
typename array<T, S>::iterator array<T, S>::begin() {
  return array_;
}

template <typename T, size_t S>
typename array<T, S>::iterator array<T, S>::end() {
  return array_ + size_ - 1;
}

template <typename T, size_t S>
bool array<T, S>::empty() {
  return size_ == 0;
}

template <typename T, size_t S>
typename array<T, S>::size_type array<T, S>::size() {
  return size_;
}

template <typename T, size_t S>
typename array<T, S>::size_type array<T, S>::max_size() {
  return S;
}

template <typename T, size_t S>
void array<T, S>::swap(array &other) {
  if (this != &other) {
    std::swap(array_, other.array_);
    std::swap(size_, other.size_);
  }
}

template <typename T, size_t S>
void array<T, S>::fill(const_reference value) {
  for (size_t i = 0; i < S; ++i) {
    array_[i] = value;
  }
}

}  // namespace s21

#endif  // S21_ARRAY_CPP