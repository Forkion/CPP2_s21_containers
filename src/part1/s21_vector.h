#ifndef S21_VECTOR_H
#define S21_VECTOR_H

#include "../s21_containers.h"

namespace s21 {

template <class T>
class vector {
  size_t _size, _capasity;
  T *_arr{nullptr};

  void change_size(size_t size, bool status) noexcept;

 public:
  using value_type = T;   // defines the type of an element (T is template
                          // parameter);  // 	using reference = T &;  //
                          // defines the type of the reference to an element
  using reference = T &;  // defines the type of the reference to an element
  using const_reference =
      const T &;         // defines the type of the constant reference
  using iterator = T *;  // or internal class VectorIterator<T> defines the type
                         // for iterating through the container
  using const_iterator =
      const T *;  // or internal class VectorConstIterator<T> defines the
                  // constant type for iterating through the container
  using size_type = size_t;  // defines the type of the container size (standard
                             // type is size_t);  //

  // Основные публичные методы для взаимодействия с классом:
  vector();  // default constructor, creates empty vector
  vector(
      size_type n);  // parameterized constructor, creates the vector of size n
  vector(std::initializer_list<value_type> const
             &items);            // initializer list constructor, creates vector
                                 // initizialized using std::initializer_list
  vector(const vector &v);       // copy constructor
  vector(vector &&v);            // move constructor
  ~vector() { delete[] _arr; };  // destructor
  vector &operator=(
      vector &&v) noexcept;  // assignment operator overload for moving object
  const int *ptr_arr() {
    return this->_arr;
  };  // Исключетильно для теста конструктора перемещения и оператора
      // копирования перемещением

  // Публичные методы для доступа к элементам класса
  reference at(size_type pos);  // access specified element with bounds checking
  reference operator[](const size_type &pos);  // 	access specified element
  const_reference front();                     // access the first element
  const_reference back();                      // access the last element
  T *data();  // direct access to the underlying _array

  // Публичные методы для итерирования по элементам класса (доступ к итераторам)
  iterator begin();  // returns an iterator to the beginning
  iterator end();    // returns an iterator to the end

  // Публичные методы для доступа к информации о наполнении контейнера
  bool empty() noexcept;      // checks whether the container is empty
  size_type size() noexcept;  // returns the number of elements
  size_type
  max_size() noexcept;  // returns the maximum possible number of elements
  void reserve(
      size_type size);  // allocate storage of size elements and copies current
                        // _array elements to a newely allocated _array
  size_type capacity() noexcept;  // returns the number of elements that can be
                                  // held in currently allocated storage
  void
  shrink_to_fit() noexcept;  // reduces memory usage by freeing unused memory

  // Публичные методы для изменения контейнера:
  void clear();  // clears the contents
  iterator insert(
      iterator pos,
      const_reference value);  // inserts elements into concrete pos and returns
                               // the iterator that points to the new element
  void erase(iterator pos);    // erases element at pos
  void push_back(const_reference value) noexcept;  // adds an element to the end
  void pop_back();                                 // removes the last element
  void swap(vector &other) noexcept;               // swaps the contents

  // дополнительные публичные методы, part 3:
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&... args);
  template <typename... Args>
  void insert_many_back(Args &&... args);
};

}  // namespace s21

#include "../part3/s21_vector.cpp"
#include "s21_vector.cpp"

#endif  // S21_VECTOR_H
