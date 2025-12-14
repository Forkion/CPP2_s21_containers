#ifndef S21_SET_H
#define S21_SET_H

#include "../s21_containers.h"

namespace s21 {

template <typename Key>
class set : public BinaryTree<Key, Key> {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;

  class iterator : public BinaryTree<Key, Key>::iterator {
   public:
    using TreeIterator = typename BinaryTree<Key, Key>::iterator;
    iterator() : TreeIterator() {}
    iterator(TreeIterator it) : TreeIterator(it) {}
    reference operator*() { return TreeIterator::operator->()->key; }
    iterator& operator++() {
      TreeIterator::operator++();
      return *this;
    }
    iterator& operator--() {
      TreeIterator::operator--();
      return *this;
    }
  };

  using const_iterator = const iterator;
  using size_type = size_t;

  set();
  set(std::initializer_list<value_type> const& items);
  set(const set& s);
  set(set&& s);
  ~set();
  set operator=(set&& s);

  iterator begin() const;
  iterator end() const;

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  std::pair<iterator, bool> insert(const value_type& value);
  void erase(iterator pos);
  void swap(set& other);
  void merge(set& other);

  iterator find(const Key& key);
  bool contains(const Key& key);

  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};

}  // namespace s21

#include "../part3/s21_set.cpp"
#include "s21_set.cpp"

#endif  // S21_SET_H
