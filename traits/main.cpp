#include <iostream>
#if defined(_MSC_VER) && defined(USE_VLD)
#include <vld.h>
#endif

template <class T>
struct iterator {
  typedef T value_type;
  T* ptr;
  iterator(T* p = nullptr) : ptr(p) { }
  T& operator*() { return *ptr; }
  T* operator->() const { return ptr; }
  
  // 错误的设计，因为迭代器不负责释放内存，另外如果拷贝迭代器，很可能造成重复释放内存而导致崩溃
  // 最佳实践是手动释放内存
  // ~MyIter() { delete ptr; }
};

// 这个traits模板类的功能是将I::value_type（如果存在的话）萃取出来为value_type，另外可以通过偏特化（partial specialization）使得
template <class I>
struct iterator_traits {  // traits 意为特性
  typedef typename I::value_type value_type;
};

template <class T>
struct iterator_traits<T*> {  // 偏特化！-- 迭代器是一个原生指针
  typedef T value_type;
};

template <class Iter>
typename Iter::value_type func(Iter iter) {  // 这里必须加上typename，因为解析模板实际上分为2个阶段
                                             // 1. 模板定义阶段：必须知道依赖名，即Iter::value_type到底是变量还是类型，默认按变量处理；
                                             // 2. 模板实例化阶段：根据实际代码，例如iterator<int>和func(ite)去实例化iterator模板类和func模板函数；
                                             // 2个阶段必须严格先后依次进行，所以我们没法直接在实例化阶段去判断Iter::value_type到底是变量还是模板，需要用户显式声明
  return *iter;
}

template <class T>
typename iterator_traits<T>::value_type func_partial_spec(T ite) {
  return *ite;
}

int main() {
  iterator<int> ite(new int(8));
  std::cout << func(ite) << std::endl;  // 输出：8

  int* ptr = new int(8);
  // 以下会报错，因为func()只支持定义了value_type的迭代器，而不支持原生指针（迭代器实际上是针对原生指针的一层封装，功能上类似）
  //std::cout << func(ptr) std::endl;  // 输出：8
  //delete ptr;

  std::cout << func_partial_spec(ite) << std::endl;
  delete ite.ptr;  // 手动释放内存，迭代器不要使用RAII管理内存。另外这里是"."，而不是"->"，因为"."是访问迭代器本身（MyIter）的成员，"->"是访问迭代器指向对象（ptr）的成员

  std::cout << func_partial_spec(ptr) << std::endl;
  delete ptr;

  return 0;
}

