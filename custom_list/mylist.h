#pragma once

#include <iostream>

template <typename T>
class ListItem;

template <typename T>
class List {
public:
  List() : _end(nullptr), _front(nullptr), _size(0) {}

  ~List() { clear(); }

  List(const List&) = default;
  List& operator=(const List&) = default;

  ListItem<T>* front() const { return _front; }
  void insert_front(const T& value);
  void insert_end(const T& value);
  void display(std::ostream& os = std::cout) const;

private:
  void clear();

  ListItem<T>* _end;
  ListItem<T>* _front;
  long _size;
};

template <typename T>
class ListItem {
public:
  explicit ListItem(const T& value, ListItem* next = nullptr)
      : _value(value), _next(next) {}

  const T& value() const { return _value; }
  ListItem* next() const { return _next; }

private:
  friend class List<T>;

  T _value;
  ListItem* _next;  // 单向链表（single linked list）
};

template <typename T>
void List<T>::clear() {
  ListItem<T>* current = _front;
  while (current != nullptr) {
    ListItem<T>* next = current->next();
    delete current;
    current = next;
  }

  _front = nullptr;
  _end = nullptr;
  _size = 0;
}

template <typename T>
void List<T>::insert_front(const T& value) {
  auto* new_item = new ListItem<T>(value, _front);
  _front = new_item;
  if (_end == nullptr) {
    _end = new_item;
  }
  ++_size;
}

template <typename T>
void List<T>::insert_end(const T& value) {
  auto* new_item = new ListItem<T>(value);
  if (_end == nullptr) {
    _front = new_item;
    _end = new_item;
  } else {
    _end->_next = new_item;
    _end = new_item;
  }
  ++_size;
}

template <typename T>
void List<T>::display(std::ostream& os) const {
  for (ListItem<T>* current = _front; current != nullptr; current = current->next()) {
    os << current->value();
    if (current->next() != nullptr) {
      os << ' ';
    }
  }
  os << std::endl;
}
