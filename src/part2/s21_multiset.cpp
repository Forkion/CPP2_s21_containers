#ifndef S21_MULTISET_CPP
#define S21_MULTISET_CPP

#include "s21_multiset.h"

namespace s21 {

template <typename Key>
const typename multiset<Key>::key_type& multiset<Key>::Iterator::operator*() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is out of range: current is null");
  }
  return *(current->value);
}

template <typename Key>
typename multiset<Key>::Iterator& multiset<Key>::Iterator::operator++() {
  if (current != nullptr) {
    if (current->value.is_end()) {  // If current node end of deque
      auto next = typename BinaryTree<Key, mapped_type>::iterator(current);
      ++next;
      current = next.operator->();  // Set current node to next node
      if (current) {                // go to begin of deque
        current->value.begin();
      }
    } else {  // If current node not end of deque
      ++(current->value);
    }
  }
  return *this;
}

template <typename Key>
typename multiset<Key>::Iterator& multiset<Key>::Iterator::operator--() {
  if (current != nullptr) {
    if (current->value.is_begin()) {  // If current node begin of deque
      auto prev = typename BinaryTree<Key, mapped_type>::iterator(current);
      --prev;
      current = prev.operator->();  // Set current node to previous node
      if (current) {                // go to end of deque
        current->value.end();
      }
    } else {  // If current node not begin of deque
      --(current->value);
    }
  }
  return *this;
}

template <typename Key>
multiset<Key>::multiset() : tree_(), size_(0) {}

template <typename Key>
multiset<Key>::multiset(std::initializer_list<value_type> const& items)
    : tree_(), size_(0) {
  for (const auto& item : items) {
    insert(item);
  }
}

template <typename Key>
multiset<Key>::multiset(const multiset& ms)
    : tree_(ms.tree_), size_(ms.size_) {}

template <typename Key>
multiset<Key>::multiset(multiset&& ms) : tree_(ms.tree_), size_(ms.size_) {
  ms.tree_.clear();
  ms.size_ = 0;
}

template <typename Key>
multiset<Key>::~multiset() {}

template <typename Key>
multiset<Key> multiset<Key>::operator=(multiset&& ms) {
  if (this != &ms) {
    tree_.swap(ms.tree_);
    size_ = ms.size_;
    ms.tree_.clear();
    ms.size_ = 0;
  }
  return *this;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::begin() const {
  multiset<Key>::iterator it(tree_.begin().operator->());
  return it;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::end() const {
  Node* currentNode = tree_.last().operator->();

  iterator it(currentNode);
  currentNode->value.end();

  return it;
}

template <typename Key>
bool multiset<Key>::empty() {
  return tree_.empty();
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::size() {
  return size_;
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::max_size() {
  return std::numeric_limits<typename multiset<Key>::size_type>::max() /
         sizeof(typename multiset<Key>::value_type);
}

template <typename Key>
void multiset<Key>::clear() {
  tree_.clear();
  size_ = 0;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::insert(
    const value_type& value) {
  mapped_type deq({value});
  auto pair = tree_.insert(value, deq);
  if (pair.second == false) {
    pair.first->value.push(value);
    pair.first->value.begin();
  }
  iterator it(pair.first.operator->());
  size_++;
  return it;
}

template <typename Key>
void multiset<Key>::erase(iterator pos) {
  Node* current = pos.operator->();
  try {
    if (current != nullptr) {
      if (*current->value) {  // may throw exception
      }
      current->value.pop();
      if (current->value.empty()) {
        tree_.erase(current);
      }
      size_--;
    }
  } catch (std::out_of_range& e) {
    throw std::out_of_range("Iterator is out of range: current is null");
  }
}

template <typename Key>
void multiset<Key>::swap(multiset& other) {
  if (this != &other) {
    tree_.swap(other.tree_);
    size_type tmpSize = size_;
    size_ = other.size_;
    other.size_ = tmpSize;
  }
}

template <typename Key>
void multiset<Key>::merge(multiset& other) {
  if (this != &other) {
    for (auto it = other.begin(); it != nullptr; ++it) {
      insert(*it);
    }
    other.clear();
    other.size_ = 0;
  }
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::count(const Key& key) {
  int count = 0;
  deque<Key>* deque = tree_.search(key);
  if (deque) {
    count = deque->size();
  }
  return count;
}

template <typename Key>
bool multiset<Key>::contains(const Key& key) {
  return tree_.contains(key);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::find(const Key& key) {
  Node* node = tree_.searchNode(key);
  return iterator(node);
}

template <typename Key>
std::pair<typename multiset<Key>::iterator, typename multiset<Key>::iterator>
multiset<Key>::equal_range(const Key& key) {
  iterator first(tree_.searchNode(key));
  iterator second(tree_.searchNode(key));
  if (second != nullptr) {
    second->value.end();
    ++second;
  }
  return std::pair<typename multiset<Key>::iterator,
                   typename multiset<Key>::iterator>(first, second);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::lower_bound(const Key& key) {
  iterator it(tree_.searchNode(key));
  if (it == nullptr) {
    it = begin();
    try {
      while (*it < key) {
        ++it;
      }
    } catch (std::out_of_range& e) {
      it = nullptr;
    }
  }
  return it;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::upper_bound(const Key& key) {
  iterator it(tree_.searchNode(key));
  if (it == nullptr) {
    it = begin();
    try {
      while (*it <= key) {
        ++it;
      }
    } catch (std::out_of_range& e) {
      it = nullptr;
    }
  } else {
    it->value.end();
    ++it;
  }
  return it;
}

}  // namespace s21

#endif  // S21_MULTISET_CPP