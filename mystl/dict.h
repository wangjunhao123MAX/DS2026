// mystl/dict.h —— 自编字典：散列表（链地址法）、跳表
// 课程：算法与数据结构 DS2026
// 说明：两种字典结构，支持 insert / find / contains，均按课程章节实现。
//       散列表装载因子超过 0.75 自动扩容再散列。
#pragma once
#include <string>
#include <utility>
#include <functional>
#include "vector.h"

namespace mystl {

// ---------- 散列表（链地址法） ----------
template <typename K, typename V>
class HashTable {
private:
    struct Entry {
        std::pair<K, V> kv;
        Entry* next;
        Entry(const K& k, const V& v, Entry* nx) : kv(k, v), next(nx) {}
    };
    Vector<Entry*> buckets_;
    std::size_t size_;

    static std::size_t defaultHash(const K& k) { return std::hash<K>{}(k); }
    std::size_t bucketOf(const K& k) const { return defaultHash(k) % buckets_.size(); }

    void rehash(std::size_t newCap) {
        Vector<Entry*> nb(newCap, nullptr);
        for (std::size_t b = 0; b < buckets_.size(); ++b) {
            Entry* e = buckets_[b];
            while (e) {
                Entry* nx = e->next;
                std::size_t nb_i = defaultHash(e->kv.first) % newCap;
                e->next = nb[nb_i];
                nb[nb_i] = e;
                e = nx;
            }
        }
        buckets_ = nb;
    }

public:
    explicit HashTable(std::size_t cap = 16) : buckets_(cap, nullptr), size_(0) {}
    ~HashTable() {
        for (std::size_t b = 0; b < buckets_.size(); ++b) {
            Entry* e = buckets_[b];
            while (e) { Entry* nx = e->next; delete e; e = nx; }
        }
    }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(const K& k, const V& v) {
        std::size_t b = bucketOf(k);
        for (Entry* e = buckets_[b]; e; e = e->next)
            if (e->kv.first == k) { e->kv.second = v; return; }
        buckets_[b] = new Entry(k, v, buckets_[b]);
        ++size_;
        // 装载因子 > 0.75 扩容
        if (size_ * 4 > buckets_.size() * 3) rehash(buckets_.size() * 2);
    }

    V* find(const K& k) {
        std::size_t b = bucketOf(k);
        for (Entry* e = buckets_[b]; e; e = e->next)
            if (e->kv.first == k) return &e->kv.second;
        return nullptr;
    }

    bool contains(const K& k) { return find(k) != nullptr; }
    std::size_t size() const { return size_; }
};

// ---------- 跳表 ----------
template <typename K, typename V>
class SkipList {
private:
    static const int MAX_LEVEL = 12;
    struct SNode {
        std::pair<K, V> kv;
        Vector<SNode*> forward; // forward[i] 为第 i 层后继
        SNode(const K& k, const V& v, int level)
            : kv(k, v), forward(level + 1, nullptr) {}
    };
    SNode* head_;
    int level_;       // 当前最高层
    std::size_t size_;
    unsigned int seed_; // 简单可复现随机源

    int randomLevel() {
        int lv = 0;
        seed_ = seed_ * 1103515245u + 12345u;
        while ((seed_ >> 16) & 1 && lv < MAX_LEVEL) {
            ++lv;
            seed_ = seed_ * 1103515245u + 12345u;
        }
        return lv;
    }

public:
    SkipList() : level_(0), size_(0), seed_(20260108u) {
        head_ = new SNode(K(), V(), MAX_LEVEL);
    }
    ~SkipList() { delete head_; }
    SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;

    void insert(const K& k, const V& v) {
        Vector<SNode*> update(MAX_LEVEL + 1, nullptr);
        SNode* x = head_;
        for (int i = level_; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->kv.first < k)
                x = x->forward[i];
            update[i] = x;
        }
        x = x->forward[0];
        if (x && !(k < x->kv.first) && !(x->kv.first < k)) {
            x->kv.second = v; // 同键覆盖
            return;
        }
        int lv = randomLevel();
        if (lv > level_) {
            for (int i = level_ + 1; i <= lv; ++i) update[i] = head_;
            level_ = lv;
        }
        SNode* nn = new SNode(k, v, lv);
        for (int i = 0; i <= lv; ++i) {
            nn->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = nn;
        }
        ++size_;
    }

    V* find(const K& k) {
        SNode* x = head_;
        for (int i = level_; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->kv.first < k)
                x = x->forward[i];
        }
        x = x->forward[0];
        if (x && !(k < x->kv.first) && !(x->kv.first < k)) return &x->kv.second;
        return nullptr;
    }

    bool contains(const K& k) { return find(k) != nullptr; }
    std::size_t size() const { return size_; }
};

} // namespace mystl
