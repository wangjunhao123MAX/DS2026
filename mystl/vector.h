// mystl/vector.h —— 自编动态数组（向量）
// 课程：算法与数据结构 DS2026
// 说明：支持尾部增删、任意位置插入/删除、随机访问、容量自动增长（倍增策略）。
//       exp4 的排序算法全部在本向量上实现。
#pragma once
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace mystl {

template <typename T>
class Vector {
public:
    Vector() : data_(nullptr), size_(0), cap_(0) {}

    explicit Vector(std::size_t n, const T& value = T())
        : data_(nullptr), size_(0), cap_(0) {
        reserve(n);
        for (std::size_t i = 0; i < n; ++i) push_back(value);
    }

    Vector(std::initializer_list<T> il) : data_(nullptr), size_(0), cap_(0) {
        reserve(il.size());
        for (const T& v : il) push_back(v);
    }

    Vector(const Vector& other) : data_(nullptr), size_(0), cap_(0) {
        reserve(other.size_);
        for (std::size_t i = 0; i < other.size_; ++i) push_back(other.data_[i]);
    }

    Vector(Vector&& other) noexcept
        : data_(other.data_), size_(other.size_), cap_(other.cap_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.cap_ = 0;
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            cap_ = other.cap_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.cap_ = 0;
        }
        return *this;
    }

    ~Vector() { delete[] data_; }

    void reserve(std::size_t newCap) {
        if (newCap <= cap_) return;
        T* nd = new T[newCap];
        for (std::size_t i = 0; i < size_; ++i) nd[i] = data_[i];
        delete[] data_;
        data_ = nd;
        cap_ = newCap;
    }

    void shrink_to_fit() {
        if (size_ == cap_) return;
        if (size_ == 0) {
            delete[] data_;
            data_ = nullptr;
            cap_ = 0;
            return;
        }
        T* nd = new T[size_];
        for (std::size_t i = 0; i < size_; ++i) nd[i] = data_[i];
        delete[] data_;
        data_ = nd;
        cap_ = size_;
    }

    void push_back(const T& v) {
        if (size_ == cap_) grow();
        data_[size_++] = v;
    }

    void pop_back() {
        if (size_ == 0) throw std::out_of_range("mystl::Vector::pop_back on empty");
        --size_;
    }

    // 在下标 pos 之前插入 v
    void insert(std::size_t pos, const T& v) {
        if (pos > size_) throw std::out_of_range("mystl::Vector::insert pos out of range");
        if (size_ == cap_) grow();
        for (std::size_t i = size_; i > pos; --i) data_[i] = data_[i - 1];
        data_[pos] = v;
        ++size_;
    }

    // 删除下标 pos 的元素，返回其副本
    T erase(std::size_t pos) {
        if (pos >= size_) throw std::out_of_range("mystl::Vector::erase pos out of range");
        T v = data_[pos];
        for (std::size_t i = pos; i + 1 < size_; ++i) data_[i] = data_[i + 1];
        --size_;
        return v;
    }

    void clear() { size_ = 0; }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return cap_; }
    bool empty() const { return size_ == 0; }

    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }

    T& at(std::size_t i) {
        if (i >= size_) throw std::out_of_range("mystl::Vector::at out of range");
        return data_[i];
    }
    const T& at(std::size_t i) const {
        if (i >= size_) throw std::out_of_range("mystl::Vector::at out of range");
        return data_[i];
    }

    T& front() { return at(0); }
    const T& front() const { return at(0); }
    T& back() { return at(size_ - 1); }
    const T& back() const { return at(size_ - 1); }

    T* data() { return data_; }
    const T* data() const { return data_; }
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

    void swap(Vector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(cap_, other.cap_);
    }

private:
    void grow() { reserve(cap_ == 0 ? 4 : cap_ * 2); }

    T* data_;
    std::size_t size_;
    std::size_t cap_;
};

} // namespace mystl
