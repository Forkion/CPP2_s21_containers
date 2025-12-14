#ifndef S21_SET_CPP
#define S21_SET_CPP

#include "s21_set.h"

namespace s21 {

template <typename Key>
set<Key>::set() : BinaryTree<Key, Key>() {}

template <typename Key>
set<Key>::set(std::initializer_list<value_type> const& items)
    : BinaryTree<Key, Key>() {
  for (const auto& item : items) {
    BinaryTree<Key, Key>::insert(item, Key());
  }
}

template <typename Key>
set<Key>::set(const set& s) : BinaryTree<Key, Key>(s) {}

template <typename Key>
set<Key>::set(set&& s) : BinaryTree<Key, Key>(std::move(s)) {}

template <typename Key>
set<Key>::~set() {}

template <typename Key>
set<Key> set<Key>::operator=(set&& s) {
  BinaryTree<Key, Key>::operator=(std::move(s));
  return *this;
}

template <typename Key>
typename set<Key>::iterator set<Key>::begin() const {
  return BinaryTree<Key, Key>::begin();
}

template <typename Key>
typename set<Key>::iterator set<Key>::end() const {
  return BinaryTree<Key, Key>::end();
}

template <typename Key>
bool set<Key>::empty() {
  return BinaryTree<Key, Key>::empty();
}

template <typename Key>
typename set<Key>::size_type set<Key>::size() {
  return BinaryTree<Key, Key>::size();
}

template <typename Key>
typename set<Key>::size_type set<Key>::max_size() {
  return std::numeric_limits<typename set<Key>::size_type>::max() /
         sizeof(typename set<Key>::value_type);
}

template <typename Key>
void set<Key>::clear() {
  BinaryTree<Key, Key>::clear();
}

template <typename Key>
std::pair<typename set<Key>::iterator, bool> set<Key>::insert(
    const value_type& value) {
  return BinaryTree<Key, Key>::insert(value, Key());
}

template <typename Key>
void set<Key>::erase(iterator pos) {
  BinaryTree<Key, Key>::erase(pos);
}

template <typename Key>
void set<Key>::swap(set& other) {
  BinaryTree<Key, Key>::swap(other);
}

template <typename Key>
void set<Key>::merge(set& other) {
  BinaryTree<Key, Key>::merge(other);
}

template <typename Key>
typename set<Key>::iterator set<Key>::find(const Key& key) {
  return iterator(BinaryTree<Key, Key>::searchNode(key));
}

template <typename Key>
bool set<Key>::contains(const Key& key) {
  return BinaryTree<Key, Key>::contains(key);
}

}  // namespace s21

#endif  // S21_SET_CPP
