#ifndef S21_LIST_CPP
#define S21_LIST_CPP

#include "s21_list.h"

namespace s21 {

template <typename value_type>
list<value_type>::list() : _head{nullptr}, _tail{nullptr}, _size{0} {}

template <typename value_type>
list<value_type>::list(size_type n)
    : _head{nullptr}, _tail{nullptr}, _size{n} {}

template <typename value_type>
list<value_type>::list(std::initializer_list<value_type> const &items)
    : _head{nullptr}, _tail{nullptr}, _size{0} {
  for (const auto &x : items) push_back(x);
}

template <typename value_type>
list<value_type>::list(const list &l)
    : _head{nullptr}, _tail{nullptr}, _size{0} {
  for (const auto &x : l) push_back(x);
}

template <typename value_type>
list<value_type>::list(list &&l)
    : _head{l._head}, _tail{l._tail}, _size{l._size} {
  if (this == &l) return;
  l._head = nullptr;
  l._tail = nullptr;
  l._size = 0;
}

template <typename value_type>
list<value_type>::~list() {
  while (_head) pop_front();
}

template <typename value_type>
list<value_type> &list<value_type>::operator=(const list &l) {
  while (_head) pop_front();

  for (const auto &x : l) push_back(x);
  return *this;
}

template <typename value_type>
list<value_type> &list<value_type>::operator=(list &&l) {
  if (this != &l) {
    while (_head) pop_front();
    this->_head = l._head;
    this->_tail = l._tail;
    this->_size = l._size;

    l._head = nullptr;
    l._tail = nullptr;
    l._size = 0;
  }
  return *this;
}

template <typename value_type>
typename list<value_type>::const_reference list<value_type>::front()
    const noexcept {
  return _head->_value;
}  //	access the first element

template <typename value_type>
typename list<value_type>::const_reference list<value_type>::back()
    const noexcept {
  return _tail->_value;
}  //	access the last element

template <typename value_type>
typename list<value_type>::iterator list<value_type>::begin() const noexcept {
  return _head;
}

template <typename value_type>
typename list<value_type>::iterator list<value_type>::end() const noexcept {
  if (_tail)
    return iterator(_tail, true);
  else
    return _head;
}

template <typename value_type>
bool list<value_type>::empty() const noexcept {
  return _size ? false : true;
}

template <typename value_type>
typename list<value_type>::size_type list<value_type>::size() const noexcept {
  return _size;
}

template <typename value_type>
typename list<value_type>::size_type list<value_type>::max_size()
    const noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(Node);
}

template <typename value_type>
void list<value_type>::clear() noexcept {
  while (_head) pop_front();
}

template <typename value_type>
typename list<value_type>::iterator list<value_type>::insert(
    iterator pos, const_reference value) noexcept {
  Node *NodePos = set_pos(_head, pos);
  if (NodePos == _head) {
    push_front(value);
    NodePos = _head;
  } else if (pos._end) {
    push_back(value);
    NodePos = _tail;
  } else {
    Node *NewNode = new Node(value);
    NewNode->_prev = NodePos->_prev;
    NewNode->_next = NodePos;
    NodePos->_prev->_next = NewNode;
    NodePos->_prev = NewNode;
    _size++;
    NodePos = NewNode;
  }
  return NodePos;
}

template <typename value_type>
void list<value_type>::erase(iterator pos) noexcept {
  Node *NodePos = set_pos(_head, pos);

  if (NodePos == _head) {
    pop_front();
  } else if (NodePos == _tail) {
    pop_back();
  } else {
    NodePos->_prev->_next = NodePos->_next;
    NodePos->_next->_prev = NodePos->_prev;
    delete NodePos;
    _size--;
  }
}

template <typename value_type>
void list<value_type>::swap(list &other) noexcept {
  Node *copy_head = this->_head;
  Node *copy_tail = this->_tail;

  this->_head = other._head;
  this->_tail = other._tail;

  other._head = copy_head;
  other._tail = copy_tail;
}

template <typename value_type>
void list<value_type>::merge(list &other) noexcept {
  if (_head->_value > other._head->_value || !_head) {
    this->splice(begin(), other);
  } else {
    iterator it = begin();
    while (!it._end) {
      if (it._iter && *it > other._head->_value) {
        this->splice(it, other);
        break;
      }
      it++;
      if (it._end) this->splice(this->end(), other);
    }
  }
}

template <typename value_type>
void list<value_type>::splice(const_iterator pos, list &other) noexcept {
  Node *NodePos = set_pos(_head, pos);

  if (!other._head) return;

  if (NodePos == _head) {
    _head = other._head;
    other._tail->_next = NodePos;
    NodePos->_prev = other._tail;
  } else if (pos._end) {
    _tail->_next = other._head;
    other._head->_prev = _tail;
  } else {
    other._head->_prev = NodePos->_prev;
    NodePos->_prev->_next = other._head;
    other._tail->_next = NodePos;
    NodePos->_prev = other._tail;
  }
  _size += other._size;
  other._head = nullptr;
  other._tail = nullptr;
  other._size = 0;
}

template <typename value_type>
void list<value_type>::reverse() noexcept {
  if (!_head) return;

  list<value_type> NewList;
  for (const auto &x : *this) NewList.push_front(x);

  *this = NewList;
}

template <typename value_type>
void list<value_type>::unique() noexcept {
  if (!_head) return;

  iterator it = this->begin();
  value_type copyValue = *it++;
  while (!it._end) {
    if (copyValue == *it) {
      this->erase(it++);
      continue;
    }
    copyValue = *it;
    it++;
  }
}

template <typename value_type>
void list<value_type>::sort() noexcept {
  if (!_head) return;

  Node *start_value = nullptr;
  Node *value = _head;
  while (value->_next) {
    value = value->_next;
    if (value->_value < value->_prev->_value) {
      start_value = value;
      value = _head;
      while (value->_next && start_value->_value > value->_value) {
        value = value->_next;
      }
      start_value->_prev->_next = start_value->_next;
      if (start_value->_next) start_value->_next->_prev = start_value->_prev;
      start_value->_prev = value->_prev;
      start_value->_next = value;
      if (value->_prev) value->_prev->_next = start_value;
      value->_prev = start_value;
      if (value == _head) _head = start_value;
    }
  }
}

template <typename value_type>
void list<value_type>::push_front(const_reference value) noexcept {
  Node *NewNode = new Node(value);
  NewNode->_next = _head;
  if (_head) _head->_prev = NewNode;
  if (!_tail) _tail = NewNode;
  _head = NewNode;
  _size++;
}

template <typename value_type>
void list<value_type>::push_back(const_reference value) noexcept {
  Node *NewNode = new Node(value);
  NewNode->_prev = _tail;
  if (_tail) _tail->_next = NewNode;
  if (!_head) _head = NewNode;
  _tail = NewNode;
  _size++;
}

template <typename value_type>
void list<value_type>::pop_front() {
  if (!_head) throw std::domain_error("List is empty");

  Node *h = _head;
  _head = _head->_next;
  if (_head)
    _head->_prev = nullptr;
  else
    _tail = nullptr;
  delete h;
  _size--;
}

template <typename value_type>
void list<value_type>::pop_back() {
  if (!_head) throw std::domain_error("List is empty");

  Node *t = _tail;
  _tail = _tail->_prev;
  if (_tail)
    _tail->_next = nullptr;
  else
    _head = nullptr;
  delete t;
  _size--;
}

}  // namespace s21

#endif  // S21_LIST_CPP
