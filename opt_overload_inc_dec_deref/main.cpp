// 重载operator++, operator--, operator*运算符
// 使用friend机制
#include <iostream>
using namespace std;

class INT {
friend ostream& operator<<(ostream& os, const INT& i);

public:
  INT(int i) : i_(i) {}

  // prefix(++INT): increment and then fetch
  // 前缀返回 INT&（引用），因为语义是“先增量再返回同一个对象”，返回引用可以避免复制并支持链式调用（++(++x)）。
  INT& operator++() {
    ++i_;  // 不建议直接使用 i_++，因为那会绕过前缀的任何扩展逻辑；使用 ++i_ 以保持一致性
    return *this;
  }

  // postfix(INT++): fetch and then increment
  // 后缀必须返回“修改之前的值”，所以通常按值返回 INT（旧值的副本）。按引用返回会返回已经被修改的对象或悬挂引用，语义不正确。
  // 这里的参数int是固定格式，是一个占位符，用于区分前缀和后缀版本的 operator++，它不参与函数调用时的参数传递。
  INT operator++(int) {
    INT temp = *this;
    ++(*this);  // 使用前缀实现以保持行为一致；也可以直接写 this->i_++，但那会绕过前缀的任何扩展逻辑
    return temp;
  }

  // prefix(--INT): decrement and then fetch
  INT& operator--() {
    --(this->i_);
    return *this;
  }

  // postfix(INT--): fetch and then decrement
  INT operator--(int) {
    INT temp = *this;
    --(*this);  // 使用前缀实现以保持行为一致
    return temp;
  }

  // dereference
  // 在 const 成员函数中返回非 const 引用是不安全的；
  // 返回 const 引用以保持 const 正确性并避免未定义行为
  const int& operator*() const {
    return i_;
  }

private:
  int i_;
};

ostream& operator<<(ostream& os, const INT& i) {
  os << '[' << i.i_ << ']';
  return os;
}

int main() {
  INT I(5);
  cout << I++ << endl;    // [5]
  cout << ++I << endl;    // [7]
  cout << I-- << endl;    // [7]
  cout << --I << endl;    // [5]
  cout << *I << endl;     // 5
}

