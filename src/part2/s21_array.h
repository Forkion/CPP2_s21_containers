#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include "../s21_containers.h"

namespace s21 {

template <typename T, size_t S>
class array {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

  array(){};
  array(std::initializer_list<value_type> const &items);
  array(const array &a);
  array(array &&a);
  ~array(){};
  array<T, S> &operator=(array &&a);

  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front();
  const_reference back();
  iterator data();

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void swap(array &other);
  void fill(const_reference value);

 private:
  size_type size_ = S;
  value_type array_[S];
};
};  // namespace s21

#include "s21_array.cpp"

#endif  // S21_ARRAY_H
