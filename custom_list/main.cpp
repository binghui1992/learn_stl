#include "mylist-iter.h"
#include <iostream>

int main() {
  List<int> mylist;

  for (int i = 0; i < 5; ++i) {
    mylist.insert_front(i);
    mylist.insert_end(i + 2);
  }
  mylist.display();

  ListIter<ListItem<int>> begin(mylist.front());
  ListIter<ListItem<int>> end;  // default 0, null
  ListIter<ListItem<int>> iter;  // default 0, null

  iter = find(begin, end, 3);
  if (iter == end) {
    std::cout << "not found" << std::endl;
  } else {
    std::cout << "found. " << iter->value() << std::endl;
  }  // 执行结果：found. 3

  iter = find(begin, end, 7);
  if (iter == end) {
    std::cout << "not found" << std::endl;
  } else {
    std::cout << "found. " << iter->value() << std::endl;
  }  // 执行结果：not found

  return 0;
}

