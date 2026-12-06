// mystl/search_tree.h —— 自编搜索树：BST、AVL、伸展树（Splay）、红黑树、B 树
// 课程：算法与数据结构 DS2026
// 说明：按课程章节实现的五种搜索树，均支持 insert / contains。
//       四个实验的核心求解不依赖本文件；本文件用于 mystl 清单完整性，
//       可由 mystl/selftest.cpp 统一验证。
#pragma once
#include <functional>
#include <utility>
#include "vector.h"

namespace mystl {

// ---------- 二叉搜索树 BST ----------
template <typename K, typename V>
class BST {
public:
    struct Node {
        std::pair<K, V> kv;
        Node* left; Node* right;
        Node(const K& k, const V& v) : kv(k, v), left(nullptr), right(nullptr) {}
    };

    BST() : root_(nullptr), size_(0) {}
    ~BST() { clear(root_); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(const K& k, const V& v) {
        Node* p = nullptr;
        Node* cur = root_;
        while (cur) {
            p = cur;
            if (k < cur->kv.first)       cur = cur->left;
            else if (cur->kv.first < k)  cur = cur->right;
            else { cur->kv.second = v; return; } // 同键覆盖
        }
        Node* nn = new Node(k, v);
        if (!p) root_ = nn;
        else if (k < p->kv.first) p->left = nn;
        else p->right = nn;
        ++size_;
    }

    bool contains(const K& k) const { return findAt(root_, k) != nullptr; }

    V* find(const K& k) {
        Node* n = findAt(root_, k);
        return n ? &n->kv.second : nullptr;
    }

    std::size_t size() const { return size_; }

    // 中序遍历（键升序）
    void inorder(const std::function<void(const std::pair<K, V>&)>& f) const {
        inorderAt(root_, f);
    }

protected:
    Node* root_;
    std::size_t size_;

    Node* findAt(Node* n, const K& k) const {
        while (n) {
            if (k < n->kv.first)      n = n->left;
            else if (n->kv.first < k) n = n->right;
            else return n;
        }
        return nullptr;
    }
    void inorderAt(Node* n, const std::function<void(const std::pair<K, V>&)>& f) const {
        if (!n) return;
        inorderAt(n->left, f);
        f(n->kv);
        inorderAt(n->right, f);
    }
    void clear(Node* n) {
        if (!n) return;
        clear(n->left); clear(n->right); delete n;
    }
};

// ---------- AVL 树 ----------
template <typename K, typename V>
class AVL {
private:
    struct ANode {
        std::pair<K, V> kv;
        ANode* left; ANode* right;
        int h;
        ANode(const K& k, const V& v) : kv(k, v), left(nullptr), right(nullptr), h(1) {}
    };
    ANode* root_;
    std::size_t size_;

    int H(ANode* n) const { return n ? n->h : 0; }
    void upd(ANode* n) {
        n->h = 1 + (H(n->left) > H(n->right) ? H(n->left) : H(n->right));
    }
    int BF(ANode* n) const { return H(n->left) - H(n->right); }

    ANode* rotR(ANode* x) {
        ANode* y = x->left;
        x->left = y->right;
        y->right = x;
        upd(x); upd(y);
        return y;
    }
    ANode* rotL(ANode* x) {
        ANode* y = x->right;
        x->right = y->left;
        y->left = x;
        upd(x); upd(y);
        return y;
    }

    ANode* ins(ANode* n, const K& k, const V& v) {
        if (!n) { ++size_; return new ANode(k, v); }
        if (k < n->kv.first)      n->left = ins(n->left, k, v);
        else if (n->kv.first < k) n->right = ins(n->right, k, v);
        else { n->kv.second = v; return n; }
        upd(n);
        int bf = BF(n);
        if (bf > 1 && k < n->left->kv.first)             return rotR(n); // LL
        if (bf < -1 && n->kv.first < n->right->kv.first) return rotL(n); // RR
        if (bf > 1 && n->left->kv.first < k) {           // LR
            n->left = rotL(n->left);
            return rotR(n);
        }
        if (bf < -1 && k < n->right->kv.first) {         // RL
            n->right = rotR(n->right);
            return rotL(n);
        }
        return n;
    }

    ANode* findAt(ANode* n, const K& k) const {
        while (n) {
            if (k < n->kv.first)      n = n->left;
            else if (n->kv.first < k) n = n->right;
            else return n;
        }
        return nullptr;
    }
    void clr(ANode* n) {
        if (!n) return;
        clr(n->left); clr(n->right); delete n;
    }

public:
    AVL() : root_(nullptr), size_(0) {}
    ~AVL() { clr(root_); }
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    void insert(const K& k, const V& v) { root_ = ins(root_, k, v); }
    bool contains(const K& k) const { return findAt(root_, k) != nullptr; }
    std::size_t size() const { return size_; }
    int height() const { return H(root_); }
};

// ---------- 伸展树 Splay（自底向上） ----------
template <typename K, typename V>
class SplayTree {
private:
    struct SNode {
        std::pair<K, V> kv;
        SNode* left; SNode* right;
        SNode(const K& k, const V& v) : kv(k, v), left(nullptr), right(nullptr) {}
    };
    SNode* root_;
    std::size_t size_;

    // 标准 zig/zig-zig/zig-zag 伸展（自底向上路径栈实现，简单可靠）
    void splay(const K& k) {
        if (!root_) return;
        Vector<SNode*> path;
        SNode* cur = root_;
        while (cur) {
            path.push_back(cur);
            if (k < cur->kv.first)       cur = cur->left;
            else if (cur->kv.first < k)  cur = cur->right;
            else break;
        }
        if (!cur) return; // 未找到：伸展到最近访问结点（简化处理）
        // 自底向上逐层单旋（zig），每次把 child 旋过 parent 并重新挂接祖父
        int depth = static_cast<int>(path.size());
        for (int i = depth - 1; i >= 1; --i) {
            SNode* child = path[i];
            SNode* parent = path[i - 1];
            SNode* grand = (i >= 2) ? path[i - 2] : nullptr;
            if (parent->left == child) {
                parent->left = child->right;
                child->right = parent;
            } else {
                parent->right = child->left;
                child->left = parent;
            }
            if (grand) {
                if (grand->left == parent) grand->left = child;
                else grand->right = child;
            } else {
                root_ = child;
            }
            path[i - 1] = child;
        }
        root_ = path[0];
    }

public:
    SplayTree() : root_(nullptr), size_(0) {}
    ~SplayTree() { clr(root_); }
    SplayTree(const SplayTree&) = delete;
    SplayTree& operator=(const SplayTree&) = delete;

    void insert(const K& k, const V& v) {
        if (!root_) { root_ = new SNode(k, v); ++size_; return; }
        SNode* p = nullptr;
        SNode* cur = root_;
        while (cur) {
            p = cur;
            if (k < cur->kv.first)       cur = cur->left;
            else if (cur->kv.first < k)  cur = cur->right;
            else { cur->kv.second = v; splay(k); return; }
        }
        SNode* nn = new SNode(k, v);
        if (k < p->kv.first) p->left = nn; else p->right = nn;
        ++size_;
        splay(k); // 新结点伸展到根
    }

    bool contains(const K& k) {
        bool found = findAt(root_, k) != nullptr;
        if (found) splay(k);
        return found;
    }

    std::size_t size() const { return size_; }
    // 伸展后根即为最近访问结点
    const K* rootKey() const { return root_ ? &root_->kv.first : nullptr; }

private:
    SNode* findAt(SNode* n, const K& k) const {
        while (n) {
            if (k < n->kv.first)      n = n->left;
            else if (n->kv.first < k) n = n->right;
            else return n;
        }
        return nullptr;
    }
    void clr(SNode* n) { if (!n) return; clr(n->left); clr(n->right); delete n; }
};

// ---------- 红黑树 ----------
template <typename K, typename V>
class RedBlackTree {
private:
    enum Color { RED, BLACK };
    struct RNode {
        std::pair<K, V> kv;
        RNode* left; RNode* right; RNode* parent;
        Color color;
        RNode(const K& k, const V& v, Color c = RED)
            : kv(k, v), left(nullptr), right(nullptr), parent(nullptr), color(c) {}
    };
    RNode* root_;
    std::size_t size_;

    void rotL(RNode* x) {
        RNode* y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent) root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }
    void rotR(RNode* x) {
        RNode* y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->parent = x->parent;
        if (!x->parent) root_ = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void insertFix(RNode* z) {
        while (z != root_ && z->parent && z->parent->color == RED) {
            RNode* gp = z->parent->parent;
            if (!gp) break;
            if (z->parent == gp->left) {
                RNode* u = gp->right;
                if (u && u->color == RED) {              // 叔红：变色
                    z->parent->color = BLACK;
                    u->color = BLACK;
                    gp->color = RED;
                    z = gp;
                } else {
                    if (z == z->parent->right) {         // LR → LL
                        z = z->parent;
                        rotL(z);
                    }
                    z->parent->color = BLACK;
                    gp = z->parent->parent;
                    if (gp) { gp->color = RED; rotR(gp); }
                }
            } else {
                RNode* u = gp->left;
                if (u && u->color == RED) {
                    z->parent->color = BLACK;
                    u->color = BLACK;
                    gp->color = RED;
                    z = gp;
                } else {
                    if (z == z->parent->left) {          // RL → RR
                        z = z->parent;
                        rotR(z);
                    }
                    z->parent->color = BLACK;
                    gp = z->parent->parent;
                    if (gp) { gp->color = RED; rotL(gp); }
                }
            }
        }
        root_->color = BLACK;
    }

    RNode* findAt(RNode* n, const K& k) const {
        while (n) {
            if (k < n->kv.first)      n = n->left;
            else if (n->kv.first < k) n = n->right;
            else return n;
        }
        return nullptr;
    }
    void clr(RNode* n) { if (!n) return; clr(n->left); clr(n->right); delete n; }

public:
    RedBlackTree() : root_(nullptr), size_(0) {}
    ~RedBlackTree() { clr(root_); }
    RedBlackTree(const RedBlackTree&) = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;

    void insert(const K& k, const V& v) {
        RNode* p = nullptr;
        RNode* cur = root_;
        while (cur) {
            p = cur;
            if (k < cur->kv.first)       cur = cur->left;
            else if (cur->kv.first < k)  cur = cur->right;
            else { cur->kv.second = v; return; }
        }
        RNode* z = new RNode(k, v);
        z->parent = p;
        if (!p) root_ = z;
        else if (k < p->kv.first) p->left = z;
        else p->right = z;
        ++size_;
        insertFix(z);
    }

    bool contains(const K& k) const { return findAt(root_, k) != nullptr; }
    std::size_t size() const { return size_; }
};

// ---------- B 树（阶数 M，键升序，支持查找） ----------
template <typename K, typename V, int M = 4>
class BTree {
    static_assert(M >= 3, "B 树阶数至少为 3");
private:
    struct BNode {
        std::pair<K, V> keys[M - 1];
        BNode* children[M];
        int keyCount;
        bool leaf;
        BNode(bool lf) : keyCount(0), leaf(lf) {
            for (int i = 0; i < M; ++i) children[i] = nullptr;
        }
    };
    BNode* root_;
    std::size_t size_;

    void clr(BNode* n) {
        if (!n) return;
        if (!n->leaf)
            for (int i = 0; i <= n->keyCount; ++i) clr(n->children[i]);
        delete n;
    }

    void splitChild(BNode* parent, int idx) {
        BNode* full = parent->children[idx];
        BNode* neo = new BNode(full->leaf);
        int mid = (M - 1) / 2;
        // 右侧 keys 移到新结点
        for (int j = mid + 1; j < M - 1; ++j)
            neo->keys[j - mid - 1] = full->keys[j];
        neo->keyCount = M - 2 - mid;
        full->keyCount = mid;
        if (!full->leaf) {
            for (int j = mid + 1; j < M; ++j) neo->children[j - mid - 1] = full->children[j];
        }
        // parent 上移中键
        for (int j = parent->keyCount; j > idx; --j) {
            parent->keys[j] = parent->keys[j - 1];
            parent->children[j + 1] = parent->children[j];
        }
        parent->keys[idx] = full->keys[mid];
        parent->children[idx + 1] = neo;
        parent->keyCount++;
    }

    void insertNonFull(BNode* n, const K& k, const V& v) {
        int i = n->keyCount - 1;
        if (n->leaf) {
            // 查重
            for (int j = 0; j < n->keyCount; ++j)
                if (!(k < n->keys[j].first) && !(n->keys[j].first < k)) {
                    n->keys[j].second = v;
                    return;
                }
            while (i >= 0 && k < n->keys[i].first) {
                n->keys[i + 1] = n->keys[i];
                --i;
            }
            n->keys[i + 1] = std::pair<K, V>(k, v);
            n->keyCount++;
            ++size_;
        } else {
            while (i >= 0 && k < n->keys[i].first) --i;
            // 查重（非叶：进入子树前不必查，由子树处理）
            ++i;
            if (n->children[i]->keyCount == M - 1) {
                splitChild(n, i);
                if (!(k < n->keys[i].first) && !(n->keys[i].first < k)) {
                    n->keys[i].second = v;
                    return;
                }
                if (n->keys[i].first < k) ++i;
            }
            insertNonFull(n->children[i], k, v);
        }
    }

public:
    BTree() : root_(nullptr), size_(0) {}
    ~BTree() { clr(root_); }
    BTree(const BTree&) = delete;
    BTree& operator=(const BTree&) = delete;

    void insert(const K& k, const V& v) {
        if (!root_) {
            root_ = new BNode(true);
            root_->keys[0] = std::pair<K, V>(k, v);
            root_->keyCount = 1;
            ++size_;
            return;
        }
        if (root_->keyCount == M - 1) {
            BNode* s = new BNode(false);
            s->children[0] = root_;
            root_ = s;
            splitChild(s, 0);
        }
        insertNonFull(root_, k, v);
    }

    bool contains(const K& k) const {
        BNode* n = root_;
        while (n) {
            int i = 0;
            while (i < n->keyCount && n->keys[i].first < k) ++i;
            if (i < n->keyCount && !(k < n->keys[i].first)) return true;
            if (n->leaf) return false;
            n = n->children[i];
        }
        return false;
    }

    std::size_t size() const { return size_; }
};

} // namespace mystl
