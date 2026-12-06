// mystl/list.h —— 自编双向链表（列表）
// 课程：算法与数据结构 DS2026
// 说明：带头尾哨兵结点的双向链表，支持两端增删、任意位置插入删除、顺序遍历。
#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace mystl {

template <typename T>
class List {
private:
    struct Node {
        T val;
        Node* prev;
        Node* next;
        Node(const T& v, Node* p, Node* n) : val(v), prev(p), next(n) {}
    };
    Node* head_; // 哨兵：head_->next 为首元素，head_->prev 为尾元素
    std::size_t size_;

public:
    List() : size_(0) {
        head_ = new Node(T(), nullptr, nullptr);
        head_->prev = head_;
        head_->next = head_;
    }

    List(const List& other) : List() {
        for (Node* p = other.head_->next; p != other.head_; p = p->next)
            push_back(p->val);
    }

    List& operator=(const List& other) {
        if (this != &other) {
            List tmp(other);
            std::swap(head_, tmp.head_);
            std::swap(size_, tmp.size_);
        }
        return *this;
    }

    ~List() {
        clear();
        delete head_;
    }

    void clear() {
        Node* p = head_->next;
        while (p != head_) {
            Node* nx = p->next;
            delete p;
            p = nx;
        }
        head_->next = head_;
        head_->prev = head_;
        size_ = 0;
    }

    void push_back(const T& v) {
        Node* n = new Node(v, head_->prev, head_);
        head_->prev->next = n;
        head_->prev = n;
        ++size_;
    }

    void push_front(const T& v) {
        Node* n = new Node(v, head_, head_->next);
        head_->next->prev = n;
        head_->next = n;
        ++size_;
    }

    void pop_back() {
        if (size_ == 0) throw std::out_of_range("mystl::List::pop_back on empty");
        Node* n = head_->prev;
        n->prev->next = head_;
        head_->prev = n->prev;
        delete n;
        --size_;
    }

    void pop_front() {
        if (size_ == 0) throw std::out_of_range("mystl::List::pop_front on empty");
        Node* n = head_->next;
        n->next->prev = head_;
        head_->next = n->next;
        delete n;
        --size_;
    }

    T& front() { return head_->next->val; }
    const T& front() const { return head_->next->val; }
    T& back() { return head_->prev->val; }
    const T& back() const { return head_->prev->val; }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // 简单迭代器：顺序遍历
    class iterator {
    public:
        iterator(Node* p = nullptr) : p_(p) {}
        T& operator*() { return p_->val; }
        iterator& operator++() { p_ = p_->next; return *this; }
        bool operator!=(const iterator& o) const { return p_ != o.p_; }
        bool operator==(const iterator& o) const { return p_ == o.p_; }
    private:
        Node* p_;
    };

    iterator begin() { return iterator(head_->next); }
    iterator end() { return iterator(head_); }

    // 按下标随机访问（O(n)，链表不支持 O(1) 下标）
    T& at(std::size_t i) {
        if (i >= size_) throw std::out_of_range("mystl::List::at out of range");
        Node* p = head_->next;
        for (std::size_t k = 0; k < i; ++k) p = p->next;
        return p->val;
    }
};

} // namespace mystl
