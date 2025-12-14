#ifndef S21_BINARY_TREE_CPP
#define S21_BINARY_TREE_CPP

#include "s21_binary_tree.h"

namespace s21 {

template <typename K, typename V>
BinaryTree<K, V>::BinaryTree() : root(nullptr), size_(0) {}

template <typename K, typename V>
BinaryTree<K, V>::BinaryTree(
    std::initializer_list<std::pair<const K, V>> const& items)
    : BinaryTree() {
  for (const auto& item : items) {
    insertKeyValue(item.first, item.second);
  }
}

template <typename K, typename V>
BinaryTree<K, V>::BinaryTree(const BinaryTree& other)
    : root(nullptr), size_(other.size_) {
  if (other.root != nullptr) {
    root = copyTree(other.root);
  }
}

template <typename K, typename V>
BinaryTree<K, V>::BinaryTree(BinaryTree&& other)
    : root(other.root), size_(other.size_) {
  other.root = nullptr;
  other.size_ = 0;
}

template <typename K, typename V>
BinaryTree<K, V>::~BinaryTree() {
  destroyTree(root);
  size_ = 0;
}

template <typename K, typename V>
BinaryTree<K, V> BinaryTree<K, V>::operator=(BinaryTree&& other) {
  if (this != &other) {
    destroyTree(root);
    root = other.root;
    other.root = nullptr;
  }
  return *this;
}

inline void print_spaces(int spaces) {
  if (spaces > 0) {
    std::cout << std::string(spaces, ' ');
  }
}

template <typename K, typename V>
void BinaryTree<K, V>::print_node(Node* node) const {
  char buffer[11];
  char buffer2[11];
  sprintf(buffer, "%d:%s", node->key, node->color ? "R" : "B");
  sprintf(buffer2, "%-10s", buffer);
  std::cout << buffer2;
}

template <typename K, typename V>
void BinaryTree<K, V>::print() const {
  if (root == nullptr) {
    std::cout << "Binary tree is empty" << std::endl;
    return;
  }

  const int nodeWidth = 10;                // width of the string field for node
  const int max_height = getHeight(root);  // max height binary tree
  const int max_width = max_height * 2 * nodeWidth;  // max width row of tree
  int height = max_height;                           // current row in tree

  queue<Node*> note_queue;
  note_queue.push(root);

  while (height > 0) {
    int nodesOnLevel = std::pow(2, max_height - height);

    // the number of spaces in the line before the first node
    print_spaces((max_width / nodesOnLevel / 2) - (nodeWidth / 2));

    for (int i = 0; i < nodesOnLevel; ++i) {
      Node* current_node = note_queue.front();
      note_queue.pop();

      if (current_node != nullptr) {
        print_node(current_node);
        note_queue.push(current_node->left);
        note_queue.push(current_node->right);
      } else {
        std::cout << "empty     ";
        note_queue.push(nullptr);
        note_queue.push(nullptr);
      }

      // print spaces between nodes
      print_spaces((max_width - (nodesOnLevel * nodeWidth)) / nodesOnLevel);
    }

    height--;
    std::cout << std::endl;
  }
}

template <typename K, typename V>
int BinaryTree<K, V>::getHeight(Node* node) const {
  if (node == nullptr) return 0;
  int leftHeight = getHeight(node->left);
  int rightHeight = getHeight(node->right);
  return std::max(leftHeight, rightHeight) + 1;
}

template <typename K, typename V>
void BinaryTree<K, V>::destroyTree(Node* node) {
  if (node != nullptr) {
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
  }
}

template <typename K, typename V>
void BinaryTree<K, V>::insertKeyValue(const K& key, const V& value) {
  Node* newNode = new Node(key, value);
  Node* parentNode = nullptr;
  Node* currentNode = root;

  while (currentNode != nullptr) {  // search place for new node
    parentNode = currentNode;

    if (newNode->key == currentNode->key) {  // if key exists, don't insert
      delete newNode;
      return;
    }

    if (newNode->key < currentNode->key) {  // move to the left or right child
      currentNode = currentNode->left;
    } else {
      currentNode = currentNode->right;
    }
  }

  newNode->parent = parentNode;

  if (parentNode == nullptr) {  // if root is empty
    root = newNode;
  } else if (newNode->key < parentNode->key) {
    parentNode->left = newNode;
  } else {
    parentNode->right = newNode;
  }

  fixInsert(newNode);
  ++size_;
}

template <typename K, typename V>
std::pair<typename BinaryTree<K, V>::iterator, bool> BinaryTree<K, V>::insert(
    const value_type& value) {
  bool success = false;
  Node* node = searchNode(value.first);

  if (node == nullptr) {  // If node doesn't exist, insert the new element
    insertKeyValue(value.first, value.second);
    node = searchNode(value.first);
    success = true;
  }

  return {iterator(node), success};
}

template <typename K, typename V>
std::pair<typename BinaryTree<K, V>::iterator, bool> BinaryTree<K, V>::insert(
    const K& key, const V& value) {
  std::pair<const K, V> pair(key, value);
  return insert(pair);
}

template <typename K, typename V>
std::pair<typename BinaryTree<K, V>::iterator, bool>
BinaryTree<K, V>::insert_or_assign(const K& key, const V& value) {
  bool created = false;
  Node* node = searchNode(key);

  if (node == nullptr) {  // If node doesn't exist, insert the new element
    insertKeyValue(key, value);
    node = searchNode(key);
    created = true;
  } else {
    node->value = value;  // update existing value
  }

  return {iterator(node), created};
}

template <typename K, typename V>
void BinaryTree<K, V>::remove(const K& key) {
  Node* to_delete = searchNode(key);
  if (to_delete == nullptr) return;  // node to delete not found

  Node* to_replace = to_delete;  // node that will replace the deleting node
  Node* child = nullptr;         // node child for replace
  bool y_original_color = to_replace->color;  // original color

  if (to_delete->left == nullptr) {  // Case 1: The node has no left node
    child = to_delete->right;
    rbTransplant(to_delete, to_delete->right);
  } else if (to_delete->right == nullptr) {  // Case 2: no right node
    child = to_delete->left;
    rbTransplant(to_delete, to_delete->left);
  } else {                                   // Case 2: two nodes
    to_replace = minimum(to_delete->right);  // search receiver
    y_original_color = to_replace->color;
    child = to_replace->right;

    if (to_replace->parent == to_delete) {  // to_replace a right deleting node
      if (child) child->parent = to_replace;  // refresh parent for right node
    } else {
      rbTransplant(to_replace, to_replace->right);
      to_replace->right = to_delete->right;
      to_replace->right->parent = to_replace;
    }

    rbTransplant(to_delete, to_replace);
    to_replace->left = to_delete->left;
    to_replace->left->parent = to_replace;
    to_replace->color = to_delete->color;
  }

  delete to_delete;  // free memory

  // restoring the properties of the red-black tree
  if (y_original_color == false) {
    if (child != nullptr) {
      fixDelete(child);
    }
  }
  --size_;
}

template <typename K, typename V>
void BinaryTree<K, V>::erase(iterator pos) {
  if (pos == nullptr) return;
  remove(pos->key);
}

template <typename K, typename V>
void BinaryTree<K, V>::clear() {
  destroyTree(root);
  root = nullptr;
  size_ = 0;
}

template <typename K, typename V>
bool BinaryTree<K, V>::empty() const {
  return root == nullptr;
}

template <typename K, typename V>
typename BinaryTree<K, V>::size_type BinaryTree<K, V>::size() const {
  return size_;
}

template <typename K, typename V>
typename BinaryTree<K, V>::size_type BinaryTree<K, V>::max_size() const {
  return std::numeric_limits<typename BinaryTree<K, V>::size_type>::max() /
         sizeof(typename BinaryTree<K, V>::value_type);
}

template <typename K, typename V>
V* BinaryTree<K, V>::search(const K& key) const {
  Node* node = searchNode(key);
  return node != nullptr ? &node->value : nullptr;
}

template <typename K, typename V>
typename BinaryTree<K, V>::Node* BinaryTree<K, V>::searchNode(
    const K& key) const {
  Node* current = root;

  while (current != nullptr && key != current->key) {
    current = (key < current->key) ? current->left : current->right;
  }

  return current != nullptr ? current : nullptr;
}

template <typename K, typename V>
bool BinaryTree<K, V>::contains(const K& key) {
  return searchNode(key) != nullptr;
}

template <typename K, typename V>
V& BinaryTree<K, V>::at(const K& key) {
  V* valuePtr = search(key);
  if (valuePtr) {
    return *valuePtr;
  } else {
    throw std::out_of_range("Key not found in the tree");
  }
}

template <typename K, typename V>
V& BinaryTree<K, V>::operator[](const K& key) {
  Node* node = searchNode(key);
  if (node) {
    return node->value;
  } else {
    insertKeyValue(key, V());  // V() creates a default value for type V.
    return searchNode(key)->value;
  }
}

template <typename K, typename V>
void BinaryTree<K, V>::swap(BinaryTree& other) {
  int tmpSize = other.size_;
  Node* tmpRoot = other.root;
  other.size_ = size_;
  other.root = root;
  this->size_ = tmpSize;
  this->root = tmpRoot;
}

template <typename K, typename V>
void BinaryTree<K, V>::merge(BinaryTree& other) {
  if (this == &other) return;
  for (auto it = other.begin(); it != other.end(); ++it) {
    insert(it->key, it->value);
  }
  other.clear();
}

template <typename K, typename V>
int BinaryTree<K, V>::getHeight() const {
  return getHeight(root);
}

template <typename K, typename V>
typename BinaryTree<K, V>::Node* BinaryTree<K, V>::Iterator::next(Node* node) {
  if (node == nullptr) return nullptr;

  // If there is a right subtree, find the minimum element in the right subtree
  if (node->right != nullptr) {
    node = node->right;
    while (node->left != nullptr) {
      node = node->left;
    }
    return node;
  }

  // Otherwise, move to the parent
  Node* parent = node->parent;
  while (parent != nullptr && node == parent->right) {
    node = parent;
    parent = parent->parent;
  }
  return parent;  // Return the parent if it exists
}

template <typename K, typename V>
typename BinaryTree<K, V>::Node* BinaryTree<K, V>::Iterator::prev(Node* node) {
  if (node == nullptr) return nullptr;

  // If there is a left subtree, find the maximum element in the left subtree
  if (node->left != nullptr) {
    node = node->left;
    while (node->right != nullptr) {
      node = node->right;
    }
    return node;
  }

  // Otherwise, move to the parent
  Node* parent = node->parent;
  while (parent != nullptr && node == parent->left) {
    node = parent;
    parent = parent->parent;
  }
  return parent;  // Return the parent if it exists
}

template <typename K, typename V>
typename BinaryTree<K, V>::Iterator BinaryTree<K, V>::begin() const {
  Node* currentNode = root;

  while (currentNode && currentNode->left != nullptr) {
    currentNode = currentNode->left;
  }

  return Iterator(currentNode);
}

template <typename K, typename V>
typename BinaryTree<K, V>::Iterator BinaryTree<K, V>::end() const {
  return Iterator(nullptr);
}

template <typename K, typename V>
typename BinaryTree<K, V>::Iterator BinaryTree<K, V>::last() const {
  Node* currentNode = root;

  while (currentNode && currentNode->right != nullptr) {
    currentNode = currentNode->right;
  }

  return Iterator(currentNode);
}

template <typename K, typename V>
typename BinaryTree<K, V>::Node* BinaryTree<K, V>::copyTree(Node* node) {
  if (node == nullptr) {
    return nullptr;
  }

  Node* newNode = new Node(node->key, node->value);
  newNode->color = node->color;
  newNode->left = copyTree(node->left);
  newNode->right = copyTree(node->right);

  if (newNode->left != nullptr) {
    newNode->left->parent = newNode;
  }
  if (newNode->right != nullptr) {
    newNode->right->parent = newNode;
  }

  return newNode;
}

template <typename K, typename V>
void BinaryTree<K, V>::fixInsert(Node* k) {
  Node* u;  // Uncle

  // While parent of k is red and k is not the root
  while (k->parent != nullptr && k->parent->color == true) {
    // If parent of k is a left child
    if (k->parent == k->parent->parent->left) {
      u = k->parent->parent->right;  // Uncle

      // Case A: Uncle is red
      if (u != nullptr && u->color == true) {
        k->parent->color = false;         // Parent becomes black
        u->color = false;                 // Uncle becomes black
        k->parent->parent->color = true;  // Grandparent becomes red
        k = k->parent->parent;            // Move up to the grandparent
      } else {
        // Case B: k is a right child
        if (k == k->parent->right) {
          k = k->parent;
          leftRotate(k);  // Perform left rotation on parent
        }
        // Case C: k is a left child
        k->parent->color = false;         // Parent becomes black
        k->parent->parent->color = true;  // Grandparent becomes red
        rightRotate(
            k->parent->parent);  // Perform right rotation on grandparent
      }
    } else {                        // If parent of k is a right child
      u = k->parent->parent->left;  // Uncle

      // Case A: Uncle is red
      if (u != nullptr && u->color == true) {
        k->parent->color = false;         // Parent becomes black
        u->color = false;                 // Uncle becomes black
        k->parent->parent->color = true;  // Grandparent becomes red
        k = k->parent->parent;            // Move up to the grandparent
      } else {
        // Case B: k is a left child
        if (k == k->parent->left) {
          k = k->parent;
          rightRotate(k);  // Perform right rotation on parent
        }
        // Case C: k is a right child
        k->parent->color = false;         // Parent becomes black
        k->parent->parent->color = true;  // Grandparent becomes red
        leftRotate(k->parent->parent);  // Perform left rotation on grandparent
      }
    }
  }

  root->color = false;  // Root is always black
}

template <typename K, typename V>
void BinaryTree<K, V>::fixDelete(Node* x) {
  if (x == nullptr) return;

  while (x != root && x->color == false) {  // x not root and black
    if (x->parent == nullptr) break;

    if (x == x->parent->left) {    // If x is a left child
      Node* w = x->parent->right;  // Brother w
      if (w == nullptr) break;

      // Case 1: Brother is red
      if (w->color == true) {
        w->color = false;         // Make the brother black
        x->parent->color = true;  // Parent becomes red
        leftRotate(x->parent);    // Perform left rotation on the parent
        w = x->parent->right;     // Update the brother reference
        if (w == nullptr) break;
      }

      bool leftChildBlack = (w->left == nullptr || w->left->color == false);
      bool rightChildBlack = (w->right == nullptr || w->right->color == false);

      // Case 2: Brother is black and both of his children are black
      if (leftChildBlack && rightChildBlack) {
        w->color = true;  // Make the brother red
        x = x->parent;    // Move to the parent
      } else {
        // Case 3: Brother is black, and the right child of the brother is red
        if (w->right == nullptr || w->right->color == false) {
          if (w->left != nullptr) {
            w->left->color = false;  // Left child of the brother becomes black
          }
          w->color = true;       // Brother becomes red
          rightRotate(w);        // Perform right rotation on the brother
          w = x->parent->right;  // Update the brother reference

          if (w == nullptr) break;
        }

        // Case 4: Brother is black, and the right child of the brother is red
        w->color = x->parent->color;  // Brother takes the parent's color
        x->parent->color = false;     // Parent becomes black

        if (w->right != nullptr) {
          w->right->color = false;  // Right child of the brother becomes black
        }

        leftRotate(x->parent);  // Perform left rotation on the parent
        x = root;               // End the process, as the tree is restored
      }
    } else {                      // If x is a right child
      Node* w = x->parent->left;  // Brother w

      if (w == nullptr) break;

      // Case 1: Brother is red
      if (w->color == true) {
        w->color = false;         // Make the brother black
        x->parent->color = true;  // Parent becomes red
        rightRotate(x->parent);   // Perform right rotation on the parent
        w = x->parent->left;      // Update the brother reference

        if (w == nullptr) break;
      }

      bool leftChildBlack = (w->left == nullptr || w->left->color == false);
      bool rightChildBlack = (w->right == nullptr || w->right->color == false);

      // Case 2: Brother is black and both of his children are black
      if (leftChildBlack && rightChildBlack) {
        w->color = true;  // Make the brother red
        x = x->parent;    // Move to the parent
      } else {
        // Case 3: Brother is black, and the left child of the brother is red
        if (w->left == nullptr || w->left->color == false) {
          if (w->right != nullptr) {
            w->right->color =
                false;  // Right child of the brother becomes black
          }
          w->color = true;      // Brother becomes red
          leftRotate(w);        // Perform left rotation on the brother
          w = x->parent->left;  // Update the brother reference

          if (w == nullptr) break;
        }

        // Case 4: Brother is black, and the left child of the brother is red
        w->color = x->parent->color;  // Brother takes the parent's color
        x->parent->color = false;     // Parent becomes black

        if (w->left != nullptr) {
          w->left->color = false;  // Left child of the brother becomes black
        }

        rightRotate(x->parent);  // Perform right rotation on the parent
        x = root;                // End the process, as the tree is restored
      }
    }
  }

  if (x != nullptr) {
    x->color = false;  // Set x's color to black
  }
}

template <typename K, typename V>
void BinaryTree<K, V>::leftRotate(Node* x) {
  Node* y = x->right;
  x->right = y->left;
  if (y->left != nullptr) {
    y->left->parent = x;
  }
  y->parent = x->parent;
  if (x->parent == nullptr) {
    root = y;
  } else if (x == x->parent->left) {
    x->parent->left = y;
  } else {
    x->parent->right = y;
  }
  y->left = x;
  x->parent = y;
}

template <typename K, typename V>
void BinaryTree<K, V>::rightRotate(Node* x) {
  Node* y = x->left;
  x->left = y->right;
  if (y->right != nullptr) {
    y->right->parent = x;
  }
  y->parent = x->parent;
  if (x->parent == nullptr) {
    root = y;
  } else if (x == x->parent->right) {
    x->parent->right = y;
  } else {
    x->parent->left = y;
  }
  y->right = x;
  x->parent = y;
}

template <typename K, typename V>
typename BinaryTree<K, V>::Node* BinaryTree<K, V>::minimum(Node* node) {
  while (node->left != nullptr) {
    node = node->left;
  }
  return node;
}

template <typename K, typename V>
void BinaryTree<K, V>::rbTransplant(Node* u, Node* v) {
  if (u->parent == nullptr) {
    root = v;
  } else if (u == u->parent->left) {
    u->parent->left = v;
  } else {
    u->parent->right = v;
  }
  if (v != nullptr) {
    v->parent = u->parent;
  }
}

}  // namespace s21

#endif  // S21_BINARY_TREE_CPP
