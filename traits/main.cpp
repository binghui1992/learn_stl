#include "mylist-iter.h"
#include <iostream>


template <class T>
struct iterator {
  typedef T value_type;
  T* ptr;
  iterator(T* p = 0) : ptr(p) { }
  T& operator*() { return *ptr; }
  T* operator->() const { return ptr; }
};

template <class Iter>
typename Iter::value_type func(Iter iter) {  // 这里必须加上typename，因为解析模板实际上分为2个阶段
                                             // 1. 模板定义阶段：必须知道依赖名，即Iter::value_type到底是变量还是类型，默认按变量处理；
                                             // 2. 模板实例化阶段：根据实际代码，例如iterator<int>和func(ite)去实例化iterator模板类和func模板函数；
                                             // 2个阶段必须严格先后依次进行，所以我们没法直接在实例化阶段去判断Iter::value_type到底是变量还是模板，需要用户显式声明
  return *iter;
}

int main() {
  iterator<int> ite(new int(8));
  std::cout << func(ite) << std::endl;  // 输出：8
  return 0;
}

