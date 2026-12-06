// mystl/stack.h —— 自编栈（LIFO）
// 课程：算法与数据结构 DS2026
// 说明：基于自编向量实现，支持入栈、出栈、取栈顶、判空。exp1 用两个栈完成中缀求值。
#pragma once
#include "vector.h"

namespace mystl {

template <typename T>
class Stack {
public:
    void push(const T& v) { data_.push_back(v); }

    void pop() {
        if (data_.empty()) throw std::out_of_range("mystl::Stack::pop on empty");
        data_.pop_back();
    }

    T& top() {
        if (data_.empty()) throw std::out_of_range("mystl::Stack::top on empty");
        return data_.back();
    }
    const T& top() const {
        if (data_.empty()) throw std::out_of_range("mystl::Stack::top on empty");
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

    // 用于 exp1 选做：显示逐步入栈/出栈过程时遍历栈内元素（栈底 → 栈顶）
    const Vector<T>& raw() const { return data_; }

private:
    Vector<T> data_;
};

} // namespace mystl
