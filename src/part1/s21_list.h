#ifndef S21_LIST_H
#define S21_LIST_H

#include "../s21_containers.h"

namespace s21 {

template <class T>
class list {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

 protected:
  struct Node {
    value_type _value;
    Node *_prev;
    Node *_next;

    Node(const_reference value)
        : _value{value}, _prev{nullptr}, _next{nullptr} {};
  };
  Node *_head;
  Node *_tail;
  size_type _size;

 public:
  class ListIterator;
  class ListConstIterator;

 private:
  Node *set_pos(Node *NodePos, const ListIterator &pos) {
    if (pos._iter && !pos._end) {
      while (NodePos != pos._iter) NodePos = NodePos->_next;
    } else if (pos._end) {
      NodePos = _tail;
    }
    return NodePos;
  };

 public:
  using iterator = ListIterator;
  using const_iterator = ListConstIterator;

  // 	// основные публичные методы для взаимодействия с классом:
  list();             //	default constructor, creates empty list
  list(size_type n);  //	parameterized constructor, creates the list of
                      // size n
  list(std::initializer_list<value_type> const
           &items);  //	initializer list constructor, creates list initizialized
                     // using std::initializer_list
  list(const list &l);  //	copy constructor
  list(list &&l);       //	move constructor
  ~list();              //	destructor
  list<value_type> &operator=(
      const list &l);  //	assignment operator overload for copy object
  list<value_type> &operator=(
      list &&l);  //	assignment operator overload for moving object

  // 	// публичные методы для доступа к элементам класса:
  // void view() const {
  // 	for(const auto &x : *this)
  // 		std::cout << x << std::endl;
  // };
  const_reference front() const noexcept;  //	access the first element
  const_reference back() const noexcept;   //	access the last element

  // 	// публичные методы для итерирования по элементам класса (доступ к
  // итераторам);  //:
  iterator begin() const noexcept;  //	returns an iterator to the beginning
  iterator end() const noexcept;    //	returns an iterator to the end

  // 	// публичные методы для доступа к информации о наполнении контейнера:
  bool empty() const noexcept;      //	checks whether the container is empty
  size_type size() const noexcept;  //	returns the number of elements
  size_type max_size()
      const noexcept;  //	returns the maximum possible number of elements

  // 	// публичные методы для изменения контейнера:
  void clear() noexcept;  //	clears the contents
  iterator insert(
      iterator pos,
      const_reference
          value) noexcept;  //	inserts element into concrete pos and returns
                            // the iterator that points to the new element
  void erase(iterator pos) noexcept;  //	erases element at pos
  void push_back(
      const_reference value) noexcept;  //	adds an element to the end
  void pop_back();                      //	removes the last element
  void push_front(
      const_reference value) noexcept;  //	adds an element to the head
  void pop_front();                     //	removes the first element
  void swap(list &other) noexcept;      //	swaps the contents
  void merge(list &other) noexcept;     //	merges two sorted lists
  void splice(const_iterator pos,
              list &other) noexcept;  //	transfers elements from list
                                      // other starting from pos
  void reverse() noexcept;            //	reverses the order of the elements
  void unique() noexcept;             //	removes consecutive duplicate elements
  void sort() noexcept;               //	sorts the elements

  // дополнительные публичные методы, part 3:
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&... args);
  template <typename... Args>
  void insert_many_back(Args &&... args);
  template <typename... Args>
  void insert_many_front(Args &&... args);
};

}  // namespace s21

#include "../part3/s21_list.cpp"
#include "s21_list.cpp"
#include "s21_list_iterators.h"

#endif  // S21_LIST_H
