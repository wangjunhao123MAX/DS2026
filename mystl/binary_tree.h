// mystl/binary_tree.h —— 自编二叉树
// 课程：算法与数据结构 DS2026
// 说明：提供二叉树结点、四种遍历（前/中/后/层序）与释放。exp2 的 Huffman 树
//       直接以本结点组织，码表由前序遍历生成。
#pragma once
#include "queue.h"
#include "vector.h"
#include <functional>

namespace mystl {

template <typename T>
struct BinNode {
    T val;
    BinNode* left;
    BinNode* right;
    explicit BinNode(const T& v, BinNode* l = nullptr, BinNode* r = nullptr)
        : val(v), left(l), right(r) {}
};

// 二叉树容器：拥有根结点，负责递归释放
template <typename T>
class BinaryTree {
public:
    using Node = BinNode<T>;

    BinaryTree() : root_(nullptr) {}
    explicit BinaryTree(Node* root) : root_(root) {}

    // 禁止拷贝（Huffman 树由优先级队列移交所有权）
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    // 允许移动
    BinaryTree(BinaryTree&& o) noexcept : root_(o.root_) { o.root_ = nullptr; }
    BinaryTree& operator=(BinaryTree&& o) noexcept {
        if (this != &o) { clear(); root_ = o.root_; o.root_ = nullptr; }
        return *this;
    }

    ~BinaryTree() { clear(); }

    void clear() { destroy(root_); root_ = nullptr; }
    Node* root() { return root_; }
    const Node* root() const { return root_; }
    bool empty() const { return root_ == nullptr; }

    // 前序遍历
    void preorder(const std::function<void(Node*)>& f) const { preorderAt(root_, f); }
    // 中序遍历
    void inorder(const std::function<void(Node*)>& f) const { inorderAt(root_, f); }
    // 后序遍历
    void postorder(const std::function<void(Node*)>& f) const { postorderAt(root_, f); }
    // 层序遍历（用自编队列）
    void levelorder(const std::function<void(Node*)>& f) const {
        if (!root_) return;
        Queue<Node*> q;
        q.enqueue(root_);
        while (!q.empty()) {
            Node* n = q.dequeue();
            f(n);
            if (n->left) q.enqueue(n->left);
            if (n->right) q.enqueue(n->right);
        }
    }

    std::size_t height() const { return heightAt(root_); }
    std::size_t nodeCount() const { return countAt(root_); }

private:
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    void preorderAt(Node* n, const std::function<void(Node*)>& f) const {
        if (!n) return; f(n); preorderAt(n->left, f); preorderAt(n->right, f);
    }
    void inorderAt(Node* n, const std::function<void(Node*)>& f) const {
        if (!n) return; inorderAt(n->left, f); f(n); inorderAt(n->right, f);
    }
    void postorderAt(Node* n, const std::function<void(Node*)>& f) const {
        if (!n) return; postorderAt(n->left, f); postorderAt(n->right, f); f(n);
    }
    std::size_t heightAt(Node* n) const {
        if (!n) return 0;
        std::size_t lh = heightAt(n->left), rh = heightAt(n->right);
        return 1 + (lh > rh ? lh : rh);
    }
    std::size_t countAt(Node* n) const {
        if (!n) return 0;
        return 1 + countAt(n->left) + countAt(n->right);
    }

    Node* root_;
};

} // namespace mystl
