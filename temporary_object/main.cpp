#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int ia[6] = {5, 4, 3, 2, 1, 0};
vector<int> iv(ia, ia + 6);

void print_using_lambda() {
  cout << "print_using_lambda" << endl;

  auto print_obj = [](const int& v) -> void {
    cout << v << ' ';
  };

  for_each(iv.begin(), iv.end(), print_obj);
}


template <class T>
class print {
public:
  void operator() (const T& v) {
    cout << v << ' ';
  }
};

void print_using_class_operation() {
  cout << "\nprint_using_class_operation" << endl;

  print<int> print_obj = print<int>();
  for_each(iv.begin(), iv.end(), print_obj);
}

int main() {
  print_using_lambda();
  print_using_class_operation();
}

