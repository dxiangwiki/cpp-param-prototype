
# C++ 参数原型：革命性的参数列表复用方案
彻底改写C++传统参数列表的使用方式，让参数列表拥有专属类型、可存储、可复用，无缝适配所有同结构函数。

## 核心特性
✅ 参数列表可存储、可复用，告别重复手写参数  
✅ 指定初始化，无视参数顺序，可读性拉满  
✅ 内置参数校验，一处定义全局生效  
✅ CRTP实现编译期多态，零运行时开销  
✅ 保留聚合类型特性，兼容C++11及以上  

## 快速使用
### 1. 引入头文件
```cpp
#include "param.h"
```

### 2. 定义参数原型
```cpp
struct two_int : basic_param<two_int> {
    int p1 = 0;
    int p2 = 0;
    // 自定义校验规则
    bool validate_impl() const {
        return p1 > 0 && p2 > 0;
    }
    // 自定义打印
    void print_impl() const {
        std::cout << p1 << " " << p2 << std::endl;
    }
};
```

### 3. 业务别名与函数适配
```cpp
// 语义化别名，无缝切换
using add_param = two_int;
using mul_param = two_int;

// 函数适配参数原型
int add(const add_param& p) {
    return p.validate() ? (p.p1 + p.p2) : 0;
}

// 调用示例
int main() {
    two_int p = {.p2=20, .p1=10}; // 无序传参
    std::cout << add(p) << std::endl; // 30
    return 0;
}
```

## 编译运行
```bash
g++ example.cpp -o param_demo -std=c++11
./param_demo
```

## 核心设计
- `basic_param`：CRTP基类，提供通用校验、打印能力，无虚函数保留聚合类型；
- 参数原型：忽略参数名，仅保留“个数+类型”的抽象模型，实现跨函数无缝复用；
- 业务别名：给原型绑定语义，兼顾可读性与复用性。


