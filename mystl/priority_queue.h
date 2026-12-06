// mystl/priority_queue.h —— 自编优先级队列（完全二叉堆 + 左式堆）
// 课程：算法与数据结构 DS2026
// 说明：
//   BinaryHeap：数组实现的完全二叉最小堆，insert/delMin 均 O(log n)。
//               exp2 的 Huffman 建树用它反复取最小权重；exp3 选做的堆优化
//               Dijkstra 也用它。
//   LeftistHeap：左式堆（斜堆变体），支持 O(log n) 的合并，演示另一种优先队列。
#pragma once
#include "vector.h"
#include <functional>

namespace mystl {

// ---------- 完全二叉最小堆 ----------
template <typename T, typename Cmp = std::less<T>>
class BinaryHeap {
public:
    BinaryHeap() = default;
    explicit BinaryHeap(const Cmp& c) : cmp_(c) {}

    void insert(const T& v) {
        data_.push_back(v);
        std::size_t i = data_.size() - 1;
        // 上滤
        while (i > 0) {
            std::size_t parent = (i - 1) / 2;
            if (cmp_(data_[i], data_[parent])) {
                std::swap(data_[i], data_[parent]);
                i = parent;
            } else break;
        }
    }

    const T& top() const {
        if (data_.empty()) throw std::out_of_range("BinaryHeap::top on empty");
        return data_[0];
    }

    void pop() {
        if (data_.empty()) throw std::out_of_range("BinaryHeap::pop on empty");
        data_[0] = data_.back();
        data_.pop_back();
        siftDown(0);
    }

    // 取最小并弹出
    T extractMin() {
        T v = top();
        pop();
        return v;
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

    // 堆化建堆（Floyd，O(n)）
    void buildHeap(const Vector<T>& items) {
        data_ = items;
        if (data_.size() <= 1) return;
        for (std::size_t i = data_.size() / 2; i-- > 0;) siftDown(i);
    }

private:
    void siftDown(std::size_t i) {
        std::size_t n = data_.size();
        while (true) {
            std::size_t l = 2 * i + 1, r = 2 * i + 2, m = i;
            if (l < n && cmp_(data_[l], data_[m])) m = l;
            if (r < n && cmp_(data_[r], data_[m])) m = r;
            if (m == i) break;
            std::swap(data_[i], data_[m]);
            i = m;
        }
    }

    Vector<T> data_;
    Cmp cmp_;
};

// ---------- 左式堆（最小堆，支持 O(log n) 合并） ----------
template <typename T, typename Cmp = std::less<T>>
class LeftistHeap {
private:
    struct Node {
        T val;
        Node* left;
        Node* right;
        int npl; // 零路径长
        Node(const T& v) : val(v), left(nullptr), right(nullptr), npl(0) {}
    };
    Node* root_;
    std::size_t size_;
    Cmp cmp_;

    Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;
        if (cmp_(b->val, a->val)) std::swap(a, b);
        a->right = merge(a->right, b);
        if (!a->left || a->left->npl < a->right->npl) std::swap(a->left, a->right);
        a->npl = a->right ? a->right->npl + 1 : 0;
        return a;
    }
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }

public:
    LeftistHeap() : root_(nullptr), size_(0) {}
    LeftistHeap(const LeftistHeap&) = delete;
    LeftistHeap& operator=(const LeftistHeap&) = delete;
    ~LeftistHeap() { destroy(root_); }

    void insert(const T& v) {
        root_ = merge(root_, new Node(v));
        ++size_;
    }

    const T& top() const {
        if (!root_) throw std::out_of_range("LeftistHeap::top on empty");
        return root_->val;
    }

    void pop() {
        if (!root_) throw std::out_of_range("LeftistHeap::pop on empty");
        Node* old = root_;
        root_ = merge(old->left, old->right);
        delete old;
        --size_;
    }

    T extractMin() { T v = top(); pop(); return v; }

    // 合并另一个堆（并入后 other 置空）
    void mergeWith(LeftistHeap& other) {
        root_ = merge(root_, other.root_);
        size_ += other.size_;
        other.root_ = nullptr;
        other.size_ = 0;
    }

    bool empty() const { return root_ == nullptr; }
    std::size_t size() const { return size_; }
};

} // namespace mystl
