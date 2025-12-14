#ifndef S21_LIST_ITERATORS_H
#define S21_LIST_ITERATORS_H

#include "s21_list.h"

namespace s21 {

template <typename value_type>
class list<value_type>::ListIterator {
 public:
  Node *_iter;
  bool _end;

 public:
  ListIterator(Node *base) : _iter{base}, _end{false} {};
  ListIterator(Node *base, bool end) : _iter{base}, _end{end} {};
  ListIterator(const ListConstIterator &other)
      : _iter(other._iter), _end{other._end} {};

  reference operator*() {
    if (_end)
      throw std::out_of_range("Attempt to dereference \"end()\" iterator.");
    return _iter->_value;
  };

  ListIterator &operator++() {
    if (!_iter->_next) _end = true;
    if (!_end) _iter = _iter->_next;

    return *this;
  };

  ListIterator operator++(int) {
    ListIterator iter = _iter;
    if (!_iter->_next) _end = true;
    if (!_end) _iter = _iter->_next;
    return iter;
  };

  ListIterator &operator+=(const int &j) {
    for (int i = 0; i < j; ++i) {
      if (!_iter->_next) {
        _end = true;
        break;
      }
      _iter = _iter->_next;
    }
    return *(this);
  };

  ListIterator &operator+(const int &other) {
    for (int i = 0; i < other; i++) {
      if (!_iter->_next) {
        _end = true;
        break;
      }
      _iter = _iter->_next;
    }
    return *(this);
  };

  int operator+(const ListIterator &other) {
    int a = 0;
    while (this->_iter != other._iter && this->_iter->_next) {
      this->_iter = this->_iter->_next;
      a++;
    }
    return a;
  };

  ListIterator operator-=(const int &j) {
    for (int i = 0; i < j && _iter->_prev; ++i) _iter = _iter->_prev;
    return _iter;
  };

  ListIterator &operator--() {
    if (_end)
      _end = false;
    else if (_iter)
      _iter = _iter->_prev;
    return *this;
  };

  ListIterator operator--(int) {
    ListIterator iter = _iter;
    if (_end)
      _end = false;
    else if (_iter)
      _iter = _iter->_prev;
    return iter;
  };

  ListIterator operator-(const int &other) {
    for (int i = 0; i < other && _iter->_prev; i++) {
      _iter = _iter->_prev;
    }
    return _iter;
  };

  int operator-(const ListIterator &other) {
    int a = 0;
    while (this->_iter != other._iter && this->_iter->_prev) {
      this->_iter = this->_iter->_prev;
      a++;
    }
    return a;
  };

  bool operator==(const ListIterator &other) {
    return this->_iter == other._iter;
  };

  bool operator!=(const ListIterator &other) { return _end != other._end; };

};  // ListIterator

template <typename value_type>
class list<value_type>::ListConstIterator {
 public:
  Node *_iter;
  bool _end;

 public:
  ListConstIterator(const Node *base) : _iter{base}, _end{false} {};
  ListConstIterator(const Node *base, bool end) : _iter{base}, _end{end} {};
  ListConstIterator(const ListIterator &other)
      : _iter(other._iter), _end{other._end} {};

  ListConstIterator operator*() { return _iter->_value; };

  ListConstIterator &operator++() {
    if (_iter) _iter = _iter->_next;
    return *this;
  };

  ListConstIterator operator++(int) {
    ListConstIterator iterNext = nullptr;
    if (_iter) {
      iterNext = _iter->_next;
      ++(*this);
    }
    return iterNext;
  };

  ListConstIterator &operator--() {
    if (_iter)
      _iter = _iter->_prev;
    else if (_end)
      _end = false;
    return *this;
  };

  ListConstIterator operator--(int) {
    ListConstIterator iterPrev = nullptr;
    if (_iter) {
      iterPrev = _iter->_prev;
      ++(*this);
    } else if (_end)
      _end = false;
    return iterPrev;
  };

  bool operator==(const ListConstIterator &other) {
    const ListConstIterator it = *this;
    return this->_iter == other._iter;
  };

  bool operator!=(const ListConstIterator &other) {
    const ListConstIterator it = *this;
    return this->_iter != other._iter;
  };

};  // ListConstIterator

}  // namespace s21

#endif  // S21_LIST_ITERATORS_H
