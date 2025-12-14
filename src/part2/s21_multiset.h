#ifndef S21_MULTISET_H
#define S21_MULTISET_H

#include "../s21_containers.h"
#include "s21_deque.h"

namespace s21 {

template <class Key>
class multiset {
 public:
  using key_type = Key;
  using mapped_type = deque<Key>;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using Node = typename BinaryTree<key_type, mapped_type>::Node;

  class Iterator {
   public:
    Iterator() : current(nullptr) {}
    Iterator(Node* node) : current(node) {
      if (current != nullptr) current->value.begin();
    }

    const key_type& operator*();
    Iterator& operator++();
    Iterator& operator--();
    Node* operator->() const { return current; }
    bool operator!=(const Iterator& other) const {
      return current != other.current;
    }
    bool operator==(const Iterator& other) const {
      return current == other.current;
    }
    bool operator!=(std::nullptr_t) const { return current != nullptr; }
    bool operator==(std::nullptr_t) const { return current == nullptr; }

   private:
    Node* current;
  };

  using iterator = Iterator;
  using const_iterator = const Iterator;
  using size_type = size_t;

  multiset();
  multiset(std::initializer_list<value_type> const& items);
  multiset(const multiset& ms);
  multiset(multiset&& ms);
  ~multiset();
  multiset operator=(multiset&& ms);

  iterator begin() const;
  iterator end() const;

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  iterator insert(const value_type& value);
  void erase(iterator pos);
  void swap(multiset& other);
  void merge(multiset& other);

  size_type count(const Key& key);
  bool contains(const Key& key);
  iterator find(const Key& key);
  std::pair<iterator, iterator> equal_range(const Key& key);
  iterator lower_bound(const Key& key);
  iterator upper_bound(const Key& key);

  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args);

 private:
  BinaryTree<key_type, mapped_type> tree_;
  size_type size_;
};
};  // namespace s21

#include "../part3/s21_multiset.cpp"
#include "s21_multiset.cpp"

#endif  // S21_MULTISET_H
