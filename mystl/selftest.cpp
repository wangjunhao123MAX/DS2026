// mystl/selftest.cpp —— mystl 自编库统一验证入口
// 课程：算法与数据结构 DS2026
// 编译：cl /nologo /std:c++17 /EHsc mystl/selftest.cpp /Fe:selftest
// 运行：selftest   （全部输出 PASS 表示各结构功能正常）
// 说明：逐个验证向量、列表、栈、队列、位图、二叉树、搜索树、字典、
//       优先级队列、图的最小功能集。
#include <iostream>
#include <string>

#include "vector.h"
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "bitmap.h"
#include "binary_tree.h"
#include "search_tree.h"
#include "dict.h"
#include "priority_queue.h"
#include "graph.h"

using namespace mystl;

static int passed = 0, failed = 0;
#define CHECK(cond, name) do { \
    if (cond) { ++passed; std::cout << "[PASS] " << name << "\n"; } \
    else { ++failed; std::cout << "[FAIL] " << name << "\n"; } \
} while (0)

int main() {
    // ---- 向量 ----
    {
        Vector<int> v;
        for (int i = 0; i < 10; ++i) v.push_back(i);
        v.insert(5, 100);
        bool ok = (v.size() == 11) && (v[5] == 100) && (v.back() == 9);
        int erased = v.erase(5);
        ok = ok && (erased == 100) && (v.size() == 10);
        CHECK(ok, "Vector push/insert/erase");
    }
    // ---- 列表 ----
    {
        List<int> l;
        l.push_back(1); l.push_back(2); l.push_front(0);
        bool ok = (l.size() == 3) && (l.front() == 0) && (l.back() == 2);
        l.pop_front();
        ok = ok && (l.front() == 1) && (l.size() == 2);
        CHECK(ok, "List push/pop front/back");
    }
    // ---- 栈 ----
    {
        Stack<int> s;
        s.push(1); s.push(2); s.push(3);
        bool ok = (s.top() == 3);
        s.pop();
        ok = ok && (s.top() == 2) && (s.size() == 2);
        CHECK(ok, "Stack LIFO");
    }
    // ---- 队列 ----
    {
        CircularQueue<int> q(4);
        q.enqueue(1); q.enqueue(2); q.enqueue(3);
        bool ok = (q.front() == 1);
        ok = ok && (q.dequeue() == 1) && (q.front() == 2);
        CHECK(ok, "CircularQueue FIFO");
    }
    // ---- 位图 ----
    {
        Bitmap b;
        b.putCode("1011");
        b.put(true);
        bool ok = (b.size() == 5) && (b.toString() == "10111");
        CHECK(ok, "Bitmap put/toString");
    }
    // ---- 二叉树遍历 ----
    {
        using N = BinNode<int>;
        N* root = new N(1, new N(2), new N(3));
        BinaryTree<int> t(root);
        std::string pre, in;
        t.preorder([&](N* n){ pre += std::to_string(n->val); });
        t.inorder([&](N* n){ in += std::to_string(n->val); });
        CHECK(pre == "123" && in == "213" && t.nodeCount() == 3, "BinaryTree traversal");
    }
    // ---- 搜索树 ----
    {
        BST<int, int> bst;
        AVL<int, int> avl;
        SplayTree<int, int> splay;
        RedBlackTree<int, int> rb;
        BTree<int, int, 4> bt;
        for (int i = 1; i <= 20; ++i) {
            bst.insert(i, i * 10);
            avl.insert(i, i * 10);
            splay.insert(i, i * 10);
            rb.insert(i, i * 10);
            bt.insert(i, i * 10);
        }
        bool ok = bst.contains(15) && !bst.contains(99);
        ok = ok && avl.contains(7) && (avl.height() <= 8);
        ok = ok && splay.contains(10);
        ok = ok && rb.contains(3) && !rb.contains(100);
        ok = ok && bt.contains(12) && !bt.contains(50);
        CHECK(ok, "Search trees BST/AVL/Splay/RB/B");
    }
    // ---- 字典 ----
    {
        HashTable<std::string, int> ht;
        ht.insert("apple", 1); ht.insert("banana", 2);
        SkipList<int, std::string> sl;
        sl.insert(5, "five"); sl.insert(3, "three");
        bool ok = ht.contains("apple") && (*ht.find("banana") == 2) && !ht.contains("xx");
        ok = ok && sl.contains(3) && (*sl.find(5) == "five") && !sl.contains(99);
        CHECK(ok, "Dict HashTable/SkipList");
    }
    // ---- 优先级队列 ----
    {
        BinaryHeap<int> bh;
        for (int x : {5, 1, 9, 3, 7}) bh.insert(x);
        bool ok = (bh.extractMin() == 1) && (bh.extractMin() == 3) && (bh.extractMin() == 5);

        LeftistHeap<int> lh;
        for (int x : {5, 1, 9, 3, 7}) lh.insert(x);
        ok = ok && (lh.extractMin() == 1) && (lh.extractMin() == 3);
        CHECK(ok, "PriorityQueue BinaryHeap/LeftistHeap");
    }
    // ---- 图 ----
    {
        GraphMatrix g(4);
        g.addEdge(0, 1, 10);
        g.addEdge(1, 2, 20);
        g.addEdge(0, 2, 100);
        g.addEdge(2, 3, 5);
        Vector<int> path; int seg, dist;
        bool bfsOk = g.bfs(0, 3, path, seg);
        bool dijOk = g.dijkstra(0, 3, path, dist);
        // BFS 最少路段走 0→2→3 共 2 段；Dijkstra 最短距离 10+20+5=35，路径 4 个点
        bool ok = bfsOk && seg == 2 && dijOk && dist == 35 && path.size() == 4;
        // 封路 1-2 后 0 到 2 应走直连 100
        g.removeEdge(1, 2);
        bool dij2 = g.dijkstra(0, 2, path, dist);
        ok = ok && dij2 && dist == 100;
        CHECK(ok, "GraphMatrix BFS/Dijkstra/封路");
    }
    {
        GraphList gl(4);
        gl.addEdge(0, 1, 10); gl.addEdge(1, 2, 20);
        gl.addEdge(0, 2, 100); gl.addEdge(2, 3, 5);
        Vector<int> path; int dist;
        bool ok = gl.dijkstra(0, 3, path, dist) && dist == 35;
        CHECK(ok, "GraphList 堆优化 Dijkstra");
    }

    std::cout << "\n==== mystl selftest: " << passed << " passed, "
              << failed << " failed ====\n";
    return failed == 0 ? 0 : 1;
}
