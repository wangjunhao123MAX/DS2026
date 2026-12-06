// mystl/graph.h —— 自编图（邻接矩阵 + 邻接表）
// 课程：算法与数据结构 DS2026
// 说明：
//   GraphMatrix：邻接矩阵，顶点用 0..n-1 整数编号，边权为 int（米）。
//               支持加边（双向道路写两个方向）、删边（封路）、恢复（开路）、
//               BFS（最少路段，用自编队列）与 Dijkstra（最短距离，记录前驱）。
//               exp3 主实现。
//   GraphList：邻接表，供 exp3 选做的堆优化 Dijkstra 使用。
#pragma once
#include "queue.h"
#include "vector.h"
#include "priority_queue.h"
#include <limits>
#include <string>

namespace mystl {

// ---------- 邻接矩阵 ----------
class GraphMatrix {
public:
    static const int INF; // 不可达标记

    GraphMatrix() : n_(0) {}
    explicit GraphMatrix(int n) { reset(n); }

    void reset(int n) {
        n_ = n;
        adj_ = Vector<Vector<int>>(n);
        for (int i = 0; i < n; ++i) {
            adj_[i] = Vector<int>(n, INF);
            adj_[i][i] = 0; // 自身距离 0，但不作为道路
        }
    }

    int vertexCount() const { return n_; }

    // 加一条双向边
    void addEdge(int u, int v, int w) {
        if (u < 0 || u >= n_ || v < 0 || v >= n_) return;
        adj_[u][v] = w;
        adj_[v][u] = w;
    }

    // 封路：删除双向边
    void removeEdge(int u, int v) {
        if (u < 0 || u >= n_ || v < 0 || v >= n_) return;
        adj_[u][v] = INF;
        adj_[v][u] = INF;
    }

    // 恢复道路（若原本有权值需重新指定）
    void restoreEdge(int u, int v, int w) { addEdge(u, v, w); }

    int weight(int u, int v) const {
        if (u < 0 || u >= n_ || v < 0 || v >= n_) return INF;
        return adj_[u][v];
    }

    bool hasEdge(int u, int v) const {
        return u != v && weight(u, v) != INF;
    }

    // ---------- BFS：最少路段（无权最短路），记录前驱 ----------
    // 返回是否可达；path 输出顶点序列，dist 输出路段数
    bool bfs(int src, int dst, Vector<int>& path, int& segments) const {
        path.clear();
        segments = -1;
        if (src < 0 || src >= n_ || dst < 0 || dst >= n_) return false;
        if (src == dst) { path.push_back(src); segments = 0; return true; }

        Vector<int> prev(n_, -1);
        Vector<bool> visited(n_, false);
        CircularQueue<int> q(n_ + 1);
        q.enqueue(src);
        visited[src] = true;

        while (!q.empty()) {
            int u = q.dequeue();
            for (int v = 0; v < n_; ++v) {
                if (v != u && hasEdge(u, v) && !visited[v]) {
                    visited[v] = true;
                    prev[v] = u;
                    if (v == dst) {
                        buildPath(prev, src, dst, path);
                        segments = static_cast<int>(path.size()) - 1;
                        return true;
                    }
                    q.enqueue(v);
                }
            }
        }
        return false; // 不可达
    }

    // ---------- Dijkstra：最短距离，记录前驱 ----------
    // 返回是否可达；path 输出顶点序列，dist 输出总距离
    bool dijkstra(int src, int dst, Vector<int>& path, int& dist) const {
        path.clear();
        dist = -1;
        if (src < 0 || src >= n_ || dst < 0 || dst >= n_) return false;
        if (src == dst) { path.push_back(src); dist = 0; return true; }

        Vector<int> d(n_, INF);
        Vector<int> prev(n_, -1);
        Vector<bool> done(n_, false);
        d[src] = 0;

        for (int iter = 0; iter < n_; ++iter) {
            // 选未处理的最小距离顶点
            int u = -1;
            int best = INF;
            for (int i = 0; i < n_; ++i) {
                if (!done[i] && d[i] < best) { best = d[i]; u = i; }
            }
            if (u == -1) break; // 剩余都不可达
            done[u] = true;
            if (u == dst) break;
            // 松弛邻接点
            for (int v = 0; v < n_; ++v) {
                if (v != u && hasEdge(u, v) && !done[v]) {
                    int nd = d[u] + adj_[u][v];
                    if (nd < d[v]) { d[v] = nd; prev[v] = u; }
                }
            }
        }

        if (d[dst] == INF) return false; // 不可达
        buildPath(prev, src, dst, path);
        dist = d[dst];
        return true;
    }

private:
    void buildPath(const Vector<int>& prev, int src, int dst, Vector<int>& path) const {
        path.clear();
        Vector<int> rev;
        for (int v = dst; v != -1; v = prev[v]) {
            rev.push_back(v);
            if (v == src) break;
        }
        for (int i = static_cast<int>(rev.size()) - 1; i >= 0; --i) path.push_back(rev[i]);
    }

    int n_;
    Vector<Vector<int>> adj_;
};

const int GraphMatrix::INF = std::numeric_limits<int>::max() / 4; // 防止相加溢出

// ---------- 邻接表（exp3 选做：堆优化 Dijkstra） ----------
struct AdjEntry {
    int to;
    int w;
};

class GraphList {
public:
    GraphList() : n_(0) {}
    explicit GraphList(int n) { reset(n); }

    void reset(int n) {
        n_ = n;
        adj_ = Vector<Vector<AdjEntry>>(n);
    }

    int vertexCount() const { return n_; }

    void addEdge(int u, int v, int w) {
        if (u < 0 || u >= n_ || v < 0 || v >= n_) return;
        AdjEntry a{v, w}; adj_[u].push_back(a);
        AdjEntry b{u, w}; adj_[v].push_back(b);
    }

    // 堆优化 Dijkstra
    struct HeapItem {
        int dist;
        int vertex;
    };
    struct HeapCmp {
        bool operator()(const HeapItem& a, const HeapItem& b) const { return a.dist < b.dist; }
    };

    bool dijkstra(int src, int dst, Vector<int>& path, int& dist) const {
        path.clear();
        dist = -1;
        if (src < 0 || src >= n_ || dst < 0 || dst >= n_) return false;
        if (src == dst) { path.push_back(src); dist = 0; return true; }

        const int INF = std::numeric_limits<int>::max() / 4;
        Vector<int> d(n_, INF);
        Vector<int> prev(n_, -1);
        Vector<bool> done(n_, false);
        d[src] = 0;

        BinaryHeap<HeapItem, HeapCmp> pq;
        pq.insert(HeapItem{0, src});

        while (!pq.empty()) {
            HeapItem cur = pq.extractMin();
            int u = cur.vertex;
            if (done[u]) continue;
            done[u] = true;
            if (u == dst) break;
            for (std::size_t k = 0; k < adj_[u].size(); ++k) {
                int v = adj_[u][k].to, w = adj_[u][k].w;
                if (!done[v] && d[u] + w < d[v]) {
                    d[v] = d[u] + w;
                    prev[v] = u;
                    pq.insert(HeapItem{d[v], v});
                }
            }
        }

        if (d[dst] == INF) return false;
        Vector<int> rev;
        for (int v = dst; v != -1; v = prev[v]) { rev.push_back(v); if (v == src) break; }
        for (int i = static_cast<int>(rev.size()) - 1; i >= 0; --i) path.push_back(rev[i]);
        dist = d[dst];
        return true;
    }

private:
    int n_;
    Vector<Vector<AdjEntry>> adj_;
};

} // namespace mystl
