#include <jjalloc.h>
#include <defalloc.h>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

template<class T>
void print(const T& v) {
  cout << v << ' ';
}

int main() {
  int ia[5] = {4,3,2,1,0};
  vector<int, JJ::allocator<int>> iv(ia, ia+5);

  // 必须显式实例化模板函数，否则报错could not deduce template argument for '_Fn'
  for_each(iv.begin(), iv.end(), print<int>);
}

