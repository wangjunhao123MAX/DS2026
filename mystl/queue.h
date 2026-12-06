// mystl/queue.h —— 自编循环队列（FIFO）
// 课程：算法与数据结构 DS2026
// 说明：数组循环队列，入队/出队均为 O(1) 摊还。exp3 的 BFS 用本队列逐层扩展。
#pragma once
#include "vector.h"

namespace mystl {

template <typename T>
class Queue {
public:
    void enqueue(const T& v) { data_.push_back(v); }
    void push(const T& v) { enqueue(v); } // 别名

    T dequeue() {
        if (data_.empty()) throw std::out_of_range("mystl::Queue::dequeue on empty");
        return data_.erase(0); // 教学版：erase 前移元素；大流量场景应换循环数组
    }
    T pop() { return dequeue(); } // 别名

    T& front() {
        if (data_.empty()) throw std::out_of_range("mystl::Queue::front on empty");
        return data_.front();
    }
    const T& front() const {
        if (data_.empty()) throw std::out_of_range("mystl::Queue::front on empty");
        return data_.front();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

private:
    Vector<T> data_;
};

// 循环队列：真正的 O(1) 出队实现，exp3 BFS 默认使用
template <typename T>
class CircularQueue {
public:
    explicit CircularQueue(std::size_t cap = 8) : buf_(cap), head_(0), tail_(0), count_(0) {}

    void enqueue(const T& v) {
        if (count_ == buf_.size()) grow();
        buf_[tail_] = v;
        tail_ = (tail_ + 1) % buf_.size();
        ++count_;
    }
    void push(const T& v) { enqueue(v); }

    T dequeue() {
        if (count_ == 0) throw std::out_of_range("mystl::CircularQueue::dequeue on empty");
        T v = buf_[head_];
        head_ = (head_ + 1) % buf_.size();
        --count_;
        return v;
    }
    T pop() { return dequeue(); }

    T& front() {
        if (count_ == 0) throw std::out_of_range("mystl::CircularQueue::front on empty");
        return buf_[head_];
    }

    bool empty() const { return count_ == 0; }
    std::size_t size() const { return count_; }

private:
    void grow() {
        Vector<T> nb(buf_.size() * 2);
        for (std::size_t i = 0; i < count_; ++i)
            nb.push_back(buf_[(head_ + i) % buf_.size()]);
        buf_ = nb;
        head_ = 0;
        tail_ = count_;
    }

    Vector<T> buf_;
    std::size_t head_, tail_, count_;
};

} // namespace mystl
