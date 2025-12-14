#ifndef S21_VECTOR_BONUS_CPP
#define S21_VECTOR_BONUS_CPP

#include "../part1/s21_vector.h"

namespace s21 {

template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args &&... args) {
  vector<value_type> new_elements({args...});
  iterator insert_position = begin() + (pos - begin());
  iterator first_inserted = insert_position;

  for (size_t i = 0; i < new_elements.size(); ++i) {
    insert_position = insert(insert_position, new_elements[i]);
    if (i == 0) {
      first_inserted = insert_position;
    }
    ++insert_position;
  }

  return first_inserted;
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args &&... args) {
  insert_many(end(), args...);
}

}  // namespace s21

#endif  // S21_VECTOR_BONUS_CPP