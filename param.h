#ifndef PARAM_H
#define PARAM_H

//[[deprecated("由于虚函数会导致无法指定初始化，不再使用")]]
//struct basic_param_ {
//	virtual ~basic_param_() = default;
//	virtual bool validate() const = 0; // 纯虚函数，强制派生类实现校验
//};


#include <iostream>
#include <string>
#include <type_traits>

//CRTP基类（无虚函数，保留聚合类型）
template <typename Derived>
struct basic_param {
	// 通用校验：调用派生类的validate_impl（如果有）
	bool validate() const {
		return static_cast<const Derived*>(this)->validate_impl();
	}
	
	// 通用打印：调用派生类的print_impl（如果有）
	void print() const {
		static_cast<const Derived*>(this)->print_impl();
	}
	
	// 空析构（非虚，不影响聚合类型）
	~basic_param() = default;
};


#endif
