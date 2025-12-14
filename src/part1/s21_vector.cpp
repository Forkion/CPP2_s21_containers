#ifndef S21_VECTOR_CPP
#define S21_VECTOR_CPP

#include "s21_vector.h"

namespace s21 {

// Основные публичные методы для взаимодействия с классом
template <typename T>
vector<T>::vector() : _size{0}, _capasity{0}, _arr{nullptr} {}

template <typename T>
vector<T>::vector(size_type n) : _size{n}, _capasity{n}, _arr(new T[n]{}) {}

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items)
    : _size(items.size()), _capasity(items.size()), _arr(new T[_capasity]{}) {
  std::copy(items.begin(), items.end(), _arr);
}

template <typename T>
vector<T>::vector(const vector &v) : vector<T>(v._capasity) {
  int i = 0;
  for (auto &x : *this) x = v._arr[i++];
}

template <typename T>
vector<T>::vector(vector &&v) : _size{v._size}, _capasity{v._capasity} {
  this->_arr = v._arr;
  v._size = 0;
  v._capasity = 0;
  v._arr = nullptr;
}

template <typename T>
void vector<T>::change_size(size_t size, bool status) noexcept {
  T *shift = new T[size]();
  if (_capasity && size && status) std::copy(begin(), end(), shift);
  _capasity = size;
  delete[] _arr;
  _arr = shift;
  shift = nullptr;
}

template <typename T>
vector<T> &vector<T>::operator=(vector &&v) noexcept {
  if (this != &v) {
    this->_size = v._size;
    this->_capasity = v._capasity;
    delete[] this->_arr;
    this->_arr = v._arr;
    v._arr = nullptr;
  }
  return *this;
}

// Публичные методы для доступа к элементам класса
template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  if (pos >= _capasity)
    throw std::out_of_range("Attempt to access a non-existent vector element.");

  return _arr[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::operator[](const size_type &pos) {
  if (!(_arr)) throw std::domain_error("Vector is equal to nullptr.");
  if (pos >= _capasity)
    throw std::out_of_range("Attempt to access a non-existent vector element.");

  return _arr[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() {
  if (!(_arr)) throw std::domain_error("Vector is equal to nullptr.");

  return *_arr;
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() {
  if (!(_arr)) throw std::domain_error("Vector is equal to nullptr.");

  return _arr[_capasity - 1];
}

template <typename T>
T *vector<T>::data() {
  if (!(_arr)) throw std::domain_error("Vector is equal to nullptr.");

  return _arr;
}

// Публичные методы для итерирования по элементам класса (доступ к итераторам)
template <typename T>
typename vector<T>::iterator vector<T>::begin() {
  if (!(_arr)) throw std::domain_error("Vector is equal to nullptr.");

  return _arr;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() {
  if (!(_arr)) throw std::domain_error("Vector is equal to nullptr.");

  return _arr + _size;
}

// Публичные методы для доступа к информации о наполнении контейнера
template <typename T>
bool vector<T>::empty() noexcept {
  return _arr ? false : true;
}

template <typename T>
typename vector<T>::size_type vector<T>::size() noexcept {
  return _size;
}

template <typename T>
typename vector<T>::size_type vector<T>::max_size() noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(value_type);
}

template <typename T>
void vector<T>::reserve(size_type size) {
  if (size > _capasity) change_size(size, true);
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() noexcept {
  return _capasity;
}

template <typename T>
void vector<T>::shrink_to_fit() noexcept {
  if (_capasity > _size) change_size(_size, true);
}

// Публичные методы для изменения контейнера:
template <typename T>
void vector<T>::clear() {
  for (auto &x : *this) x = 0;
  _size = 0;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  if (pos < begin())
    throw std::out_of_range("Attempt to access a non-existent vector element.");
  if (pos > end())
    throw std::out_of_range("Attempt to access a non-existent vector element.");

  size_type index = pos - _arr;
  if (_size >= _capasity) {
    size_type new_capacity = _capasity == 0 ? 1 : 2 * _capasity;
    change_size(new_capacity, true);
  }
  std::move_backward(_arr + index, _arr + _size, _arr + _size + 1);
  _arr[index] = value;
  _size++;
  return _arr + index;
}

template <typename T>
void vector<T>::erase(iterator pos) {
  if (!_size || pos > end() || pos < begin())
    throw std::out_of_range("Attempt to access a non-existent vector element.");

  T *shift = new T[_size - 1]{};
  for (auto *i = begin(), j = 0; i < end(); ++i) {
    if (i == pos) continue;
    shift[j++] = *i;
  }
  delete[] _arr;
  _arr = shift;
  shift = nullptr;
  _size--;
}

template <typename T>
void vector<T>::push_back(const_reference value) noexcept {
  if (_size == _capasity)
    change_size(_capasity ? _capasity * 2 : _capasity + 1, true);
  _arr[_size++] = value;
}

template <typename T>
void vector<T>::pop_back() {
  if (!_size)
    throw std::out_of_range("Attempt to access a non-existent vector element.");

  _arr[_size - 1] = 0;
  _size--;
}

template <typename T>
void vector<T>::swap(vector &other) noexcept {
  vector<T> shift(other);
  other = std::move(*this);
  (*this) = std::move(shift);
}

}  // namespace s21

#endif  // S21_VECTOR_CPP
