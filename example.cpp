#include "param.h"  // 引入核心头文件
#include <iostream> // 用于打印输出
#include <string>   // 演示字符串参数原型

// ====================== 示例1：基础双整数参数原型 ======================
// 定义双整数参数原型（核心：个数+类型，参数名仅为语义）
struct two_int_param : basic_param<two_int_param>
{
    int num1 = 0; // 默认值，支持缺省传参
    int num2 = 0;

    // 实现校验逻辑（约定的validate_impl方法）
    bool validate_impl() const
    {
        // 校验规则：两个数都大于0
        return num1 > 0 && num2 > 0;
    }

    // 实现打印逻辑（约定的print_impl方法）
    void print_impl() const
    {
        std::cout << "[双整数参数] num1: " << num1 << ", num2: " << num2 << std::endl;
    }
};

// 语义化别名：给原型绑定业务场景
using add_param = two_int_param;      // 加法专用参数
using multiply_param = two_int_param; // 乘法专用参数
using print_param = two_int_param;    // 打印专用参数

// 适配双整数原型的加法函数
int add(const add_param &p)
{
    if (!p.validate())
    {
        std::cerr << "[加法] 参数非法！" << std::endl;
        return 0;
    }
    return p.num1 + p.num2;
}

// 适配双整数原型的乘法函数
int multiply(const multiply_param &p)
{
    if (!p.validate())
    {
        std::cerr << "[乘法] 参数非法！" << std::endl;
        return 0;
    }
    return p.num1 * p.num2;
}

// ====================== 示例2：扩展-字符串+整数参数原型 ======================
// 定义“字符串+整数”参数原型（验证不同结构的原型复用）
struct str_int_param : basic_param<str_int_param>
{
    std::string str; // 字符串参数
    int num = 0;     // 整数参数

    bool validate_impl() const
    {
        // 校验规则：字符串非空 + 整数≥0
        return !str.empty() && num >= 0;
    }

    void print_impl() const
    {
        std::cout << "[字符串+整数参数] str: " << str << ", num: " << num << std::endl;
    }
};

// 适配该原型的业务函数：打印用户信息
void print_user_info(const str_int_param &p)
{
    if (!p.validate())
    {
        std::cerr << "[用户信息] 参数非法！" << std::endl;
        return;
    }
    std::cout << "用户名：" << p.str << "，用户等级：" << p.num << std::endl;
}

// ====================== 主函数：演示所有核心用法 ======================
int main()
{
    std::cout << "===== 示例1：双整数参数原型演示 =====" << std::endl;

    // 1. 指定初始化：无视顺序，灵活传参
    add_param ap = {.num2 = 20, .num1 = 10}; // 乱序传参，完全支持
    std::cout << "加法结果：" << add(ap) << std::endl;

    // 2. 参数列表可存储、可复用
    multiply_param mp = ap; // 直接复制复用加法参数
    std::cout << "乘法结果：" << multiply(mp) << std::endl;

    // 3. 缺省传参（利用默认值）+ 校验失败场景
    two_int_param invalid_param = {.num1 = -5}; // num2默认0，校验失败
    add(invalid_param);                         // 输出参数非法

    // 4. 调用通用print方法
    print_param pp = {.num1 = 30, .num2 = 5};
    pp.print(); // 调用基类的print()，实际执行print_impl()

    std::cout << "\n===== 示例2：字符串+整数参数原型演示 =====" << std::endl;

    // 5. 不同原型的适配演示
    str_int_param user_param = {.str = "张三", .num = 5};
    print_user_info(user_param); // 正常输出

    // 6. 校验失败场景：字符串为空
    str_int_param invalid_user = {.str = "", .num = 3};
    print_user_info(invalid_user); // 输出参数非法

    return 0;
}