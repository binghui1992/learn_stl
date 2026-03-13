// file: jjalloc.h
#pragma once

#include <new>          // for placement new
#include <cstddef>      // for ptrdiff_t, size_t
#include <cstdlib>      // for exit()
#include <climits>      // for UNIX_MAX
#include <iostream>     // for cerr

namespace JJ
{

template <class T>
inline T* _allocate(ptrdiff_t size, T*) {
  set_new_handler(0);
  T* tmp = (T*)(::operator new((size_t) (size * sizeof(T))));
  if (tmp == 0) {
    cerr << "out of memory" << endl;
    exit(1);
  }

  return tmp;
}

template <class T>
inline void _deallocate(T* buffer) {
  ::operator delete(buffer);
}

template <class T1, class T2>
inline void _construct(T1* p, const T2& value) {
  new(p) T1(value);   // placement new. invoke ctor of T1
}

template <class T>
inline void _destroy(T* ptr) {
  ptr->~T();
}

template <class T>
class allocator {
public:
  // ========== 新增：显式默认构造/析构（MSVC 要求） ==========
  allocator() noexcept = default; // 禁用编译器报错
  // ~allocator() noexcept = default; // 禁用编译器不会报错

  // ========== 核心修复：模板拷贝构造函数（支持跨类型转换） ==========
  // 禁用编译器报错:static_cast': cannot convert from 'JJ::allocator<int>' to 'JJ::allocator<U>'
  template <class U>
  allocator(const allocator<U>&) noexcept {}

  typedef T               value_type;
  typedef T*              pointer;
  typedef const T*        const_pointer;
  typedef T&              reference;
  typedef const T&        const_reference;
  typedef size_t          size_type;
  typedef ptrdiff_t       difference_type;

  // rebind allocator of type U
  // 禁用后依然正常编译和运行
  template <class U>
  struct rebind {
    typedef allocator<U> other;
  };

  // hint used for locality. ref.[Austern],p189
  pointer allocate(size_type n, const void* /*hint*/=0) {
    return _allocate((difference_type)n, (pointer)0);
  }

  void deallocate(pointer p, size_type /*n*/) { _deallocate(p); }

  void construct(pointer p, const T& value) {
    _construct(p, value);
  }

  void destroy(pointer p) { _destroy(p); }

  pointer address(reference x) { return (pointer)&x; }

  const_pointer const_address(const_reference x) { return (const_pointer)&x; }

  size_type max_size() const {
    return size_type(UINT_MAX/sizeof(T));
  }
};

}  // end of namespace JJ
