#pragma once

#include "mylist.h"

template <class Item>
struct ListIter {
  Item* ptr;

  explicit ListIter(Item* p = nullptr) : ptr(p) {}

  // 不必实现 copy constructor，因为编译器提供的缺省行为已经足够
  // 不必实现 operator=，因为编译器提供的缺省行为已经足够

  Item& operator*() const { return *ptr; }
  Item* operator->() const { return ptr; }

  // 以下两个operator++ 遵循标准做法
  // (1) pre-increment operator
  ListIter& operator++() {
    ptr = ptr->next();
    return *this;
  }

  // (2) post-increment operator
  ListIter operator++(int) {
    ListIter tmp = *this;
    ++(*this);
    return tmp;
  }

  bool operator==(const ListIter& i) const {
    return i.ptr == ptr;
  }

  bool operator!=(const ListIter& i) const {
    return !(*this == i);
  }
};

template <class Iterator, class T>
Iterator find(Iterator first, Iterator last, const T& value) {
  while (first != last && first->value() != value) {
    ++first;
  }
  return first;
}
