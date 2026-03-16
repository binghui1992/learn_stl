// 我们不赞成包含此文件。这是原始的 HP default allocator。提供它只是为了
// 回溯兼容
//
// DO NOT USE THIS FILE 不要使用这个文件，除非你手上的容器是以旧式做法
// 完成————那就需要一个拥有HP-style interface 的空间配置器。SGI STL 使用
// 不同的 allocator 接口。SGI-style allocators 不带有任何与对象型别相关
// 的参数；它们只响应 void* 指针。此文件并不包含于任何其他 SGI STL 头文件

#pragma once

#include <new.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>
#include <iostream>
#include <algorithm>

// 后续通过::allocate访问
template <class T>
inline T* allocate(ptrdiff_t size, T*) {
  set_new_handler(0);
  T* tmp = (T*)(::operator new((size_t)(size * sizeof(T))));
  if (tmp == 0) {
    std::cerr << "out of memory" << std::endl;
    exit(1);
  }

  return tmp;
}

template <class T>
void deallocate(T* buffer) {
  ::operator delete(buffer);
}

template <class T>
class allocator {
public:
  typedef T value_type;
  typedef T* pointer;
  typedef const T* const_pointer;
  typedef T& reference;
  typedef const T& const_reference;
  // size_t和ptrdiff_t的大小和指针大小相同，即32位下均为4 B，64位下均为8 B
  typedef size_t size_type;
  typedef ptrdiff_t difference_type;
  
  pointer allocate(size_type n) {
    return ::allocate((difference_type)n, (pointer)0);  // 这里的::allocate表示全局范围的allocate，即之前定义的allocate函数，所以allocator::allocate只是一层封装，干活的是之前定义的allocate函数
  }

  void deallocate(pointer p) { ::deallocate(p); }
  pointer address(reference x) { return (pointer)&x; }
  const_pointer const_address(const_reference x) { return (const_pointer)&x; }
  size_type init_page_size() {
    return std::max(size_type(1), size_type(4096/sizeof(T)));
  }
  size_type max_size() {
    return std::max(size_type(1), size_type(UINT_MAX/sizeof(T)));
  }
};

// 特化版本（specialization）。
// template<>是必须的
template<> class allocator<void> {
public:
  typedef void* pointer;
};

