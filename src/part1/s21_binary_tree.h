#ifndef S21_BINARY_TREE_H
#define S21_BINARY_TREE_H

#include <cstdio>

#include "../s21_containers.h"
#include "s21_queue.h"

namespace s21 {
template <typename K, typename V>
class BinaryTree {
 public:
  using key_type = K;
  using mapped_type = V;
  using value_type = std::pair<const key_type, mapped_type>;
  using size_type = size_t;

  struct Node {
    K key;
    V value;
    bool color;  // true = red, false = black
    Node* left;
    Node* right;
    Node* parent;

    Node(K k, V v)
        : key(k),
          value(v),
          color(true),
          left(nullptr),
          right(nullptr),
          parent(nullptr) {}
  };

  BinaryTree();
  BinaryTree(std::initializer_list<std::pair<const K, V>> const& items);
  BinaryTree(const BinaryTree& other);
  BinaryTree(BinaryTree&& other);
  ~BinaryTree();
  BinaryTree operator=(BinaryTree&& other);

  void print() const;

  void insertKeyValue(const K& key, const V& value);
  void remove(const K& key);
  void clear();

  bool empty() const;
  size_type size() const;
  size_type max_size() const;
  int getHeight() const;

  V* search(const K& key) const;
  Node* searchNode(const K& key) const;
  bool contains(const K& key);
  V& at(const K& key);
  V& operator[](const K& key);

  void swap(BinaryTree& other);
  void merge(BinaryTree& other);

  class Iterator {
   public:
    Iterator() : current(nullptr) {}
    Iterator(Node* node) : current(node) {}

    Node& operator*() { return *current; }
    Iterator& operator++() { return *this = Iterator(next(current)); }
    Iterator& operator--() { return *this = Iterator(prev(current)); }
    Node* operator->() const { return current; }
    bool operator!=(const Iterator& other) const {
      return current != other.current;
    }
    bool operator==(const Iterator& other) const {
      return current == other.current;
    }

   private:
    Node* current;
    Node* next(Node* node);
    Node* prev(Node* node);
  };

  using iterator = Iterator;
  using const_iterator = const Iterator;

  std::pair<iterator, bool> insert(const value_type& value);
  std::pair<iterator, bool> insert(const K& key, const V& value);
  std::pair<iterator, bool> insert_or_assign(const K& key, const V& value);
  void erase(iterator pos);

  Iterator begin() const;
  Iterator end() const;
  Iterator last() const;

 private:
  Node* root;
  size_type size_;

  Node* copyTree(Node* node);
  void fixInsert(Node* k);
  void fixDelete(Node* x);
  void rbTransplant(Node* u, Node* v);
  void leftRotate(Node* x);
  void rightRotate(Node* x);
  Node* minimum(Node* node);

  int getHeight(Node* node) const;
  void print_node(Node* node) const;
  void destroyTree(Node* node);
};
}  // namespace s21

#include "s21_binary_tree.cpp"

#endif  // S21_BINARY_TREE_H