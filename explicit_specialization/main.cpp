#include <iostream>

// 将__STL_TEMPLATE_NULL 定义为template<>是可以的
// 若定义为空，则编译失败（即使GCC也失败）
#define __STL_TEMPLATE_NULL template<>
// #define __STL_TEMPLATE_NULL

template <class Key> struct hash {
  void operator() () { std::cout << "hash<T>" << std::endl; }
};

// explicit specialization
__STL_TEMPLATE_NULL struct hash<char> {
  void operator() () { std::cout << "hash<char>" << std::endl; }
};

// explicit specialization
__STL_TEMPLATE_NULL struct hash<unsigned char> {
  void operator() () { std::cout << "hash<unsigned char>" << std::endl; }
};

int main() {
  hash<long> t1;
  hash<char> t2;
  hash<unsigned char> t3;

  t1();  // hash<T>
  t2();  // hash<char>
  t3();  // hash<unsigned char>
}

