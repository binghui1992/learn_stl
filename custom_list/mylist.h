#pragma once

#include <iostream>
#include <memory>

template <typename T>
class ListItem;

template <typename T>
class List {
public:
  List() : _end(nullptr), _front(nullptr), _size(0) {}

  ~List() = default;

  List(const List&) = delete;
  List& operator=(const List&) = delete;
  List(List&&) = default;
  List& operator=(List&&) = default;

  ListItem<T>* front() const { return _front.get(); }
  void insert_front(const T& value);
  void insert_end(const T& value);
  void display(std::ostream& os = std::cout) const;

 private:
  ListItem<T>* _end;
  std::unique_ptr<ListItem<T>> _front;
  long _size;
};

template <typename T>
class ListItem {
 public:
  explicit ListItem(const T& value) : _value(value), _next(nullptr) {}

  const T& value() const { return _value; }
  ListItem* next() const { return _next.get(); }

 private:
  friend class List<T>;

  T _value;
  std::unique_ptr<ListItem> _next;  // 单向链表（single linked list）
};

template <typename T>
void List<T>::insert_front(const T& value) {
  auto new_item = std::make_unique<ListItem<T>>(value);
  new_item->_next = std::move(_front);
  _front = std::move(new_item);
  if (_end == nullptr) {
    _end = _front.get();
  }
  ++_size;
}

template <typename T>
void List<T>::insert_end(const T& value) {
  auto new_item = std::make_unique<ListItem<T>>(value);
  ListItem<T>* new_end = new_item.get();
  if (_end == nullptr) {
    _front = std::move(new_item);
    _end = _front.get();
  } else {
    _end->_next = std::move(new_item);
    _end = new_end;
  }
  ++_size;
}

template <typename T>
void List<T>::display(std::ostream& os) const {
  for (ListItem<T>* current = _front.get(); current != nullptr; current = current->next()) {
    os << current->value();
    if (current->next() != nullptr) {
      os << ' ';
    }
  }
  os << std::endl;
}
