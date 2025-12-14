#include "s21_main_test.h"

using s21::BinaryTree;

TEST(binary_tree, constructor) {
  BinaryTree<int, int> tree;
  EXPECT_EQ(tree.getHeight(), 0);
}

TEST(binary_tree, constructor_initializer_list) {
  BinaryTree<int, int> tree = {{1, 1}, {2, 2}, {3, 3}};
  EXPECT_EQ(*tree.search(1), 1);
  EXPECT_EQ(*tree.search(2), 2);
  EXPECT_EQ(*tree.search(3), 3);
}

TEST(binary_tree, constructor_copy) {
  BinaryTree<int, int> tree1;
  tree1.insertKeyValue(10, 100);
  tree1.insertKeyValue(5, 50);
  tree1.insertKeyValue(20, 200);
  BinaryTree<int, int> tree2 = tree1;

  EXPECT_EQ(*tree2.search(10), 100);
  EXPECT_EQ(*tree2.search(5), 50);
  EXPECT_EQ(*tree2.search(20), 200);

  tree1.insertKeyValue(15, 150);
  EXPECT_EQ(*tree1.search(15), 150);
  EXPECT_EQ(tree2.search(15), nullptr);
}

TEST(binary_tree, constructor_move) {
  BinaryTree<int, int> tree1;
  tree1.insertKeyValue(10, 100);
  tree1.insertKeyValue(5, 50);
  tree1.insertKeyValue(20, 200);

  BinaryTree<int, int> tree2 = std::move(tree1);

  EXPECT_EQ(*tree2.search(10), 100);
  EXPECT_EQ(*tree2.search(5), 50);
  EXPECT_EQ(*tree2.search(20), 200);

  EXPECT_EQ(tree1.search(10), nullptr);
  EXPECT_EQ(tree1.search(5), nullptr);
  EXPECT_EQ(tree1.search(20), nullptr);
}

TEST(binary_tree, constructor_move_empty) {
  BinaryTree<int, int> tree1;

  BinaryTree<int, int> tree2 = std::move(tree1);

  EXPECT_EQ(tree2.search(10), nullptr);
  EXPECT_EQ(tree1.search(10), nullptr);
}

TEST(binary_tree, operator_assignment) {
  BinaryTree<int, int> tree1;
  tree1.insertKeyValue(1, 100);
  tree1.insertKeyValue(2, 200);

  BinaryTree<int, int> tree2;
  tree2 = std::move(tree1);

  EXPECT_EQ(*tree2.search(1), 100);
  EXPECT_EQ(*tree2.search(2), 200);

  EXPECT_EQ(tree1.search(1), nullptr);
  EXPECT_EQ(tree1.search(2), nullptr);
}

TEST(binary_tree, print) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 100);
  tree.insertKeyValue(2, 300);
  tree.insertKeyValue(5, 400);
  tree.insertKeyValue(3, 700);
  tree.insertKeyValue(0, 500);

  // capture standart output and check expected output
  testing::internal::CaptureStdout();
  tree.print();
  std::string output = testing::internal::GetCapturedStdout();
  std::string expected_output =
      "                         2:B                                            "
      "             \n"
      "          1:B                           5:B                           \n"
      "  0:R            empty          3:R            empty          \n";
  EXPECT_EQ(output, expected_output);
}

TEST(binary_tree, print_empty) {
  BinaryTree<int, int> tree;

  testing::internal::CaptureStdout();
  tree.print();
  std::string output = testing::internal::GetCapturedStdout();
  std::string expected_output = "Binary tree is empty\n";
  EXPECT_EQ(output, expected_output);
}

TEST(binary_tree, insert) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 100);
  tree.insertKeyValue(2, 300);
  tree.insertKeyValue(5, 400);
  tree.insertKeyValue(3, 700);
  tree.insertKeyValue(0, 500);
  EXPECT_EQ(tree.getHeight(), 3);
}

TEST(binary_tree, insert_2) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(100, 100);
  tree.insertKeyValue(60, 60);
  tree.insertKeyValue(145, 145);
  tree.insertKeyValue(110, 110);
  tree.insertKeyValue(76, 76);
  tree.insertKeyValue(21, 21);
  tree.insertKeyValue(21, 500);

  auto it = tree.begin();

  EXPECT_EQ((*it).key, 21);
  EXPECT_EQ((*++it).key, 60);
  EXPECT_EQ((*++it).key, 76);
  EXPECT_EQ((*++it).key, 100);
  EXPECT_EQ((*++it).key, 110);
  EXPECT_EQ((*++it).key, 145);

  EXPECT_FALSE(++it != tree.end());
}

TEST(binary_tree, remove) {
  BinaryTree<int, int> tree;

  tree.insertKeyValue(4, 400);
  tree.insertKeyValue(5, 500);
  tree.remove(5);
  EXPECT_EQ(tree.search(5), nullptr);
  EXPECT_EQ(*tree.search(4), 400);
  tree.remove(4);
  tree.remove(4);
  EXPECT_EQ(tree.size(), 0);

  tree.insertKeyValue(3, 350);
  tree.insertKeyValue(2, 150);
  tree.remove(3);
  EXPECT_EQ(tree.size(), 1);
  EXPECT_EQ(*tree.search(2), 150);
  tree.remove(2);

  while (tree.size() < 900) {
    int randValue = rand() % 1000;
    tree.insertKeyValue(randValue, randValue);
  }
  while (tree.size() > 0) {
    int randValue = rand() % 1000;
    tree.remove(randValue);
  }
}

TEST(binary_tree, clear) {
  BinaryTree<int, int> tree;
  for (int i = 0; i < 10; ++i) {
    tree.insertKeyValue(i, i * 10);
  }

  EXPECT_EQ(tree.size(), 10);
  tree.clear();
  EXPECT_EQ(tree.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(binary_tree, clear_empty_tree) {
  BinaryTree<int, int> tree;
  EXPECT_EQ(tree.size(), 0);
  tree.clear();
  EXPECT_EQ(tree.size(), 0);
}

TEST(binary_tree, empty) {
  BinaryTree<int, int> tree;
  EXPECT_TRUE(tree.empty());
  tree.insertKeyValue(1, 100);
  EXPECT_FALSE(tree.empty());
  tree.remove(1);
  EXPECT_TRUE(tree.empty());
}

TEST(binary_tree, size) {
  BinaryTree<int, int> tree;

  EXPECT_EQ(tree.size(), 0);

  tree.insertKeyValue(1, 1);
  EXPECT_EQ(tree.size(), 1);

  tree.insertKeyValue(2, 2);
  EXPECT_EQ(tree.size(), 2);

  tree.insertKeyValue(3, 3);
  EXPECT_EQ(tree.size(), 3);

  tree.remove(2);
  EXPECT_EQ(tree.size(), 2);
}

TEST(binary_tree, size_after_multiple_insertions) {
  BinaryTree<int, int> tree;

  for (int i = 0; i < 100; ++i) {
    tree.insertKeyValue(i, i * 10);
    EXPECT_EQ(tree.size(), i + 1);
  }
}

TEST(binary_tree, size_after_removal) {
  BinaryTree<int, int> tree;

  for (int i = 0; i < 10; ++i) {
    tree.insertKeyValue(i, i * 10);
  }

  EXPECT_EQ(tree.size(), 10);

  for (int i = 0; i < 10; ++i) {
    tree.remove(i);
    EXPECT_EQ(tree.size(), 9 - i);
  }

  EXPECT_EQ(tree.size(), 0);
}

TEST(binary_tree, max_size) {
  BinaryTree<int, int> tree;
  EXPECT_GT(tree.max_size(), 0);
}

TEST(binary_tree, search) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 90);
  tree.insertKeyValue(3, 70);
  tree.insertKeyValue(5, 50);
  tree.insertKeyValue(8, 30);
  tree.insertKeyValue(9, 20);
  tree.insertKeyValue(100, 70);

  EXPECT_EQ(*tree.search(100), 70);
  EXPECT_EQ(*tree.search(1), 90);
  EXPECT_EQ(*tree.search(3), 70);
  EXPECT_EQ(*tree.search(8), 30);
  EXPECT_EQ(*tree.search(5), 50);
  EXPECT_EQ(*tree.search(9), 20);
  EXPECT_EQ(tree.search(6), nullptr);
}

TEST(binary_tree, searchNode) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 90);
  tree.insertKeyValue(3, 70);
  tree.insertKeyValue(5, 50);
  tree.insertKeyValue(8, 30);
  tree.insertKeyValue(9, 20);
  tree.insertKeyValue(100, 70);

  BinaryTree<int, int>::Node* node = tree.searchNode(100);
  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->key, 100);
  EXPECT_EQ(node->value, 70);

  node = tree.searchNode(1);
  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->key, 1);
  EXPECT_EQ(node->value, 90);

  node = tree.searchNode(3);
  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->key, 3);
  EXPECT_EQ(node->value, 70);

  node = tree.searchNode(8);
  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->key, 8);
  EXPECT_EQ(node->value, 30);

  node = tree.searchNode(9);
  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->key, 9);
  EXPECT_EQ(node->value, 20);

  node = tree.searchNode(6);
  EXPECT_EQ(node, nullptr);
}

TEST(binary_tree, contains) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 90);
  tree.insertKeyValue(3, 70);
  tree.insertKeyValue(5, 50);
  tree.insertKeyValue(8, 30);
  tree.insertKeyValue(9, 20);
  tree.insertKeyValue(100, 70);

  EXPECT_TRUE(tree.contains(100));
  EXPECT_TRUE(tree.contains(1));
  EXPECT_TRUE(tree.contains(3));
  EXPECT_TRUE(tree.contains(8));
  EXPECT_TRUE(tree.contains(5));
  EXPECT_TRUE(tree.contains(9));

  EXPECT_FALSE(tree.contains(6));
}

TEST(binary_tree, at) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 90);
  tree.insertKeyValue(3, 70);
  tree.insertKeyValue(5, 50);

  EXPECT_EQ(tree.at(1), 90);
  EXPECT_EQ(tree.at(3), 70);
  EXPECT_EQ(tree.at(5), 50);

  EXPECT_THROW(tree.at(6), std::out_of_range);
}

TEST(binary_tree, operator_bracket) {
  BinaryTree<int, int> tree;

  tree.insertKeyValue(1, 1);
  tree.insertKeyValue(2, 2);
  tree.insertKeyValue(3, 3);

  EXPECT_EQ(tree[1], 1);
  EXPECT_EQ(tree[2], 2);
  EXPECT_EQ(tree[3], 3);

  EXPECT_EQ(tree[4], 0);
  EXPECT_EQ(tree[4], 0);
}

TEST(binary_tree, operator_bracket_default_value) {
  BinaryTree<int, int> tree;
  EXPECT_EQ(tree[10], 0);
  EXPECT_EQ(tree[10], 0);
}

TEST(binary_tree, operator_bracket_multiple_insertions) {
  BinaryTree<int, int> tree;

  tree[1] = 100;
  tree[2] = 200;

  EXPECT_EQ(tree[1], 100);
  EXPECT_EQ(tree[2], 200);

  EXPECT_EQ(tree[3], 0);
}

TEST(binary_tree, getHeight) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 1);

  EXPECT_EQ(tree.getHeight(), 1);
}

TEST(binary_tree, swap) {
  BinaryTree<int, int> tree1;
  BinaryTree<int, int> tree2;
  tree1.insert(1, 1);
  tree1.insert(2, 2);
  tree1.insert(3, 3);
  tree2.insert(4, 4);
  tree2.insert(5, 5);

  EXPECT_EQ(tree1.size(), 3);
  EXPECT_EQ(tree2.size(), 2);

  tree1.swap(tree2);

  EXPECT_EQ(tree1.size(), 2);
  EXPECT_EQ(tree2.size(), 3);
  EXPECT_EQ(*tree1.search(4), 4);
  EXPECT_EQ(*tree1.search(5), 5);
  EXPECT_EQ(*tree2.search(1), 1);
  EXPECT_EQ(*tree2.search(2), 2);
  EXPECT_EQ(*tree2.search(3), 3);
}

TEST(binary_tree, merge) {
  BinaryTree<int, int> tree1;
  BinaryTree<int, int> tree2;
  tree1.insert(1, 1);
  tree1.insert(2, 2);
  tree2.insert(3, 3);
  tree2.insert(4, 4);
  EXPECT_EQ(tree1.size(), 2);
  EXPECT_EQ(tree2.size(), 2);

  tree1.merge(tree2);
  EXPECT_EQ(tree1.size(), 4);
  EXPECT_TRUE(tree1.contains(1));
  EXPECT_TRUE(tree1.contains(2));
  EXPECT_TRUE(tree1.contains(3));
  EXPECT_TRUE(tree1.contains(4));
  EXPECT_EQ(tree2.size(), 0);
}

TEST(binary_tree, merge_empty_trees) {
  BinaryTree<int, int> tree1;
  BinaryTree<int, int> tree2;

  tree1.merge(tree2);
  EXPECT_EQ(tree1.size(), 0);
  EXPECT_EQ(tree2.size(), 0);
}

TEST(binary_tree, merge_with_self) {
  BinaryTree<int, int> tree;
  tree.insert(1, 1);
  tree.insert(2, 2);

  tree.merge(tree);
  EXPECT_EQ(tree.size(), 2);
  EXPECT_TRUE(tree.contains(1));
  EXPECT_TRUE(tree.contains(2));
}

TEST(binary_tree, iterator_insert) {
  BinaryTree<int, int> tree;

  auto result1 = tree.insert({1, 10});
  EXPECT_TRUE(result1.second);
  EXPECT_EQ(result1.first->key, 1);
  EXPECT_EQ(result1.first->value, 10);

  auto result2 = tree.insert({2, 20});
  EXPECT_TRUE(result2.second);
  EXPECT_EQ(result2.first->key, 2);
  EXPECT_EQ(result2.first->value, 20);

  auto result3 = tree.insert({1, 30});
  EXPECT_FALSE(result3.second);
  EXPECT_EQ(result3.first->value, 10);

  auto result4 = tree.insert({3, 30});
  EXPECT_TRUE(result4.second);
  EXPECT_EQ(result4.first->key, 3);
  EXPECT_EQ(result4.first->value, 30);

  EXPECT_EQ(tree.size(), 3);
}

TEST(binary_tree, iterator_insert_multiple_elements) {
  BinaryTree<int, int> tree;

  for (int i = 0; i < 10; ++i) {
    auto result = tree.insert({i, i * 10});
    EXPECT_TRUE(result.second);
    EXPECT_EQ(result.first->key, i);
    EXPECT_EQ(result.first->value, i * 10);
  }

  EXPECT_EQ(tree.size(), 10);

  auto result = tree.insert({5, 50});
  EXPECT_FALSE(result.second);
}

TEST(binary_tree, insert_new_element) {
  BinaryTree<int, int> tree;
  auto result = tree.insert(1, 1);

  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);
}

TEST(binary_tree, insert_duplicate_key) {
  BinaryTree<int, int> tree;
  tree.insert(1, 1);

  auto result = tree.insert(1, 1);
  EXPECT_FALSE(result.second);
}

TEST(binary_tree, insert_multi_elements) {
  BinaryTree<int, int> tree;
  auto result1 = tree.insert(1, 1);
  auto result2 = tree.insert(2, 2);
  auto result3 = tree.insert(3, 3);

  EXPECT_TRUE(result1.second);
  EXPECT_TRUE(result2.second);
  EXPECT_TRUE(result3.second);

  EXPECT_EQ(result1.first->key, 1);
  EXPECT_EQ(result2.first->key, 2);
  EXPECT_EQ(result3.first->key, 3);
}

TEST(binary_tree, insert_or_assign) {
  BinaryTree<int, int> tree;

  auto result = tree.insert_or_assign(1, 1);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 1);

  result = tree.insert_or_assign(1, 10);
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->key, 1);
  EXPECT_EQ(result.first->value, 10);

  result = tree.insert_or_assign(2, 2);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->key, 2);
  EXPECT_EQ(result.first->value, 2);

  result = tree.insert_or_assign(2, 20);
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->key, 2);
  EXPECT_EQ(result.first->value, 20);
}

TEST(binary_tree, erase_single_element) {
  BinaryTree<int, int> tree;
  tree.insert(1, 1);
  tree.insert(2, 2);
  tree.insert(3, 3);

  auto it = BinaryTree<int, int>::Iterator(tree.searchNode(2));
  tree.erase(it);
  EXPECT_FALSE(tree.contains(2));
  EXPECT_TRUE(tree.contains(1));
  EXPECT_TRUE(tree.contains(3));
}

TEST(binary_tree, erase_no_element) {
  BinaryTree<int, int> tree;
  tree.insert(1, 1);
  tree.insert(2, 2);
  tree.insert(3, 3);

  auto it = BinaryTree<int, int>::Iterator(tree.searchNode(4));
  tree.erase(it);
  EXPECT_TRUE(tree.contains(1));
  EXPECT_TRUE(tree.contains(2));
  EXPECT_TRUE(tree.contains(3));
}

TEST(binary_tree, begin_and_end) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(5, 5);
  tree.insertKeyValue(7, 7);
  tree.insertKeyValue(3, 3);

  EXPECT_EQ((*tree.begin()).key, 3);
  EXPECT_FALSE(tree.end() != nullptr);
}

TEST(binary_tree, last) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(5, 5);
  tree.insertKeyValue(7, 7);
  tree.insertKeyValue(3, 3);

  EXPECT_EQ((*tree.last()).key, 7);
}

TEST(binary_tree, iterator_operator_arrow) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 1);
  tree.insertKeyValue(3, 3);
  tree.insertKeyValue(5, 5);

  auto it = tree.begin();

  EXPECT_EQ(it->key, 1);
  EXPECT_EQ(it->value, 1);

  ++it;
  EXPECT_EQ(it->key, 3);
  EXPECT_EQ(it->value, 3);

  ++it;
  EXPECT_EQ(it->key, 5);
  EXPECT_EQ(it->value, 5);

  ++it;
  EXPECT_FALSE(it != tree.end());
}

TEST(binary_tree, iterator_operator_arrow_2) {
  BinaryTree<int, int> tree;
  auto it = tree.begin();
  EXPECT_FALSE(it != tree.end());
}

TEST(binary_tree, iterator_increment_decrement) {
  BinaryTree<int, int> tree;
  tree.insertKeyValue(1, 1);
  tree.insertKeyValue(3, 3);
  tree.insertKeyValue(5, 5);
  tree.insertKeyValue(2, 2);
  tree.insertKeyValue(6, 6);
  tree.insertKeyValue(7, 7);

  auto it = tree.begin();

  EXPECT_EQ(it->key, 1);
  EXPECT_EQ(it->value, 1);

  ++it;
  EXPECT_EQ(it->key, 2);
  EXPECT_EQ(it->value, 2);

  ++it;
  EXPECT_EQ(it->key, 3);
  EXPECT_EQ(it->value, 3);

  ++it;
  EXPECT_EQ(it->key, 5);
  EXPECT_EQ(it->value, 5);

  ++it;
  EXPECT_EQ(it->key, 6);
  EXPECT_EQ(it->value, 6);

  ++it;
  EXPECT_EQ(it->key, 7);
  EXPECT_EQ(it->value, 7);

  --it;
  EXPECT_EQ(it->key, 6);
  EXPECT_EQ(it->value, 6);

  --it;
  EXPECT_EQ(it->key, 5);
  EXPECT_EQ(it->value, 5);

  --it;
  EXPECT_EQ(it->key, 3);
  EXPECT_EQ(it->value, 3);

  --it;
  EXPECT_EQ(it->key, 2);
  EXPECT_EQ(it->value, 2);

  --it;
  EXPECT_EQ(it->key, 1);
  EXPECT_EQ(it->value, 1);

  --it;
  EXPECT_TRUE(it == tree.end());
}