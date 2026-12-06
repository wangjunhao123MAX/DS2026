#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "graph.h"  
#include "vector.h"

using namespace mystl;

class CampusMap {
public:
    bool load(const std::string& path) {
        std::ifstream fin(path);
        if (!fin) { std::cerr << "无法打开地图文件: " << path << "\n"; return false; }
        int n = 0, m = 0;
        fin >> n >> m;
        ids_ = Vector<std::string>(n);
        names_ = Vector<std::string>(n);
        for (int i = 0; i < n; ++i) {
            fin >> ids_[i] >> names_[i];
        }
        g_.reset(n);
        weights_ = Vector<Vector<int>>(n); 
        for (int i = 0; i < n; ++i) weights_[i] = Vector<int>(n, -1);
        for (int k = 0; k < m; ++k) {
            std::string a, b; int w;
            fin >> a >> b >> w;
            int u = indexOf(a), v = indexOf(b);
            if (u < 0 || v < 0) {
                std::cerr << "道路端点编号无效: " << a << " " << b << "\n";
                return false;
            }
            g_.addEdge(u, v, w);
            weights_[u][v] = w;
            weights_[v][u] = w;
        }
        return true;
    }
    int indexOf(const std::string& id) const {
        for (int i = 0; i < ids_.size(); ++i)
            if (ids_[i] == id) return i;
        return -1;
    }

    std::string label(int i) const { return ids_[i] + " " + names_[i]; }
    bool close(const std::string& a, const std::string& b, std::string& msg) {
        int u = indexOf(a), v = indexOf(b);
        if (u < 0 || v < 0) { msg = "无效地点编号"; return false; }
        if (weights_[u][v] < 0) { msg = "该道路不存在"; return false; }
        if (!g_.hasEdge(u, v)) { msg = "道路已处于封闭状态"; return false; }
        g_.removeEdge(u, v);
        msg = "已封闭道路 " + a + "—" + b + "（" + std::to_string(weights_[u][v]) + " 米）";
        return true;
    }
    bool open(const std::string& a, const std::string& b, std::string& msg) {
        int u = indexOf(a), v = indexOf(b);
        if (u < 0 || v < 0) { msg = "无效地点编号"; return false; }
        if (weights_[u][v] < 0) { msg = "该道路不存在"; return false; }
        if (g_.hasEdge(u, v)) { msg = "道路已处于通行状态"; return false; }
        g_.restoreEdge(u, v, weights_[u][v]);
        msg = "已恢复道路 " + a + "—" + b + "（" + std::to_string(weights_[u][v]) + " 米）";
        return true;
    }
    std::string queryBFS(const std::string& a, const std::string& b) const {
        int u = indexOf(a), v = indexOf(b);
        if (u < 0) return "错误: " + a + " 为无效地点编号";
        if (v < 0) return "错误: " + b + " 为无效地点编号";
        Vector<int> path; int seg = -1;
        if (!g_.bfs(u, v, path, seg))
            return "错误: " + b + " 从 " + a + " 不可达（BFS）";
        int sum = 0;
        for (std::size_t i = 0; i + 1 < path.size(); ++i)
            sum += g_.weight(path[i], path[i + 1]);
        return formatPath(path, seg, sum, "BFS 最少路段");
    }
    std::string queryDistance(const std::string& a, const std::string& b,
                              const std::string& via = "") const {
        int u = indexOf(a), v = indexOf(b);
        if (u < 0) return "错误: " + a + " 为无效地点编号";
        if (v < 0) return "错误: " + b + " 为无效地点编号";
        if (via.empty()) {
            Vector<int> path; int dist = -1;
            if (!g_.dijkstra(u, v, path, dist))
                return "错误: " + b + " 从 " + a + " 不可达（Dijkstra）";
            return formatPath(path, static_cast<int>(path.size()) - 1, dist, "Dijkstra 最短距离");
        }
        int w = indexOf(via);
        if (w < 0) return "错误: " + via + " 为无效地点编号";
        Vector<int> p1, p2; int d1 = -1, d2 = -1;
        if (!g_.dijkstra(u, w, p1, d1))
            return "错误: 经停点 " + via + " 从 " + a + " 不可达";
        if (!g_.dijkstra(w, v, p2, d2))
            return "错误: " + b + " 从经停点 " + via + " 不可达";
        for (std::size_t i = 1; i < p2.size(); ++i) p1.push_back(p2[i]);
        return formatPath(p1, static_cast<int>(p1.size()) - 1, d1 + d2,
                          "Dijkstra 最短距离（经停 " + via + "）");
    }

private:
    std::string formatPath(const Vector<int>& path, int seg, int dist,
                           const std::string& mode) const {
        std::string s = "[" + mode + "] ";
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (i) s += " → ";
            s += label(path[i]);
        }
        s += "，" + std::to_string(seg) + " 段";
        if (dist >= 0) s += "、" + std::to_string(dist) + " 米";
        return s;
    }

    GraphMatrix g_;
    Vector<std::string> ids_, names_;
    Vector<Vector<int>> weights_;  
};
static void interactive(CampusMap& map) {
    std::cout << "校园导航交互模式。命令:\n"
              << "  bfs <起> <终>            最少路段查询\n"
              << "  distance <起> <终> [经停] 最短距离查询\n"
              << "  close <端> <端>          封闭双向道路\n"
              << "  open <端> <端>           恢复双向道路\n"
              << "  quit                     退出\n";
    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;
        std::istringstream is(line);
        std::string cmd;
        if (!(is >> cmd)) continue;
        if (cmd == "quit" || cmd == "exit") break;
        if (cmd == "bfs") {
            std::string a, b;
            if (!(is >> a >> b)) { std::cout << "用法: bfs <起点> <终点>\n"; continue; }
            std::cout << map.queryBFS(a, b) << "\n";
        } else if (cmd == "distance") {
            std::string a, b, via;
            if (!(is >> a >> b)) { std::cout << "用法: distance <起点> <终点> [经停点]\n"; continue; }
            is >> via;
            std::cout << map.queryDistance(a, b, via) << "\n";
        } else if (cmd == "close") {
            std::string a, b;
            if (!(is >> a >> b)) { std::cout << "用法: close <端点> <端点>\n"; continue; }
            std::string msg;
            map.close(a, b, msg);
            std::cout << msg << "\n";
        } else if (cmd == "open") {
            std::string a, b;
            if (!(is >> a >> b)) { std::cout << "用法: open <端点> <端点>\n"; continue; }
            std::string msg;
            map.open(a, b, msg);
            std::cout << msg << "\n";
        } else {
            std::cout << "未知命令: " << cmd << "\n";
        }
    }
    std::cout << "再见。\n";
}
static void runDemo(CampusMap& map) {
    std::cout << "=== 演示案例（主地图 campus_map.txt）===\n\n";

    std::cout << "1) BFS 查询 01 → 08\n";
    std::cout << map.queryBFS("01", "08") << "\n";
    std::cout << "   预期: 西区正门 → 翔宇楼 → 逸夫图书馆，2 段、440 米\n\n";

    std::cout << "2) Dijkstra 查询 01 → 08\n";
    std::cout << map.queryDistance("01", "08") << "\n";
    std::cout << "   预期: 01 → 09 → 30 → 08，3 段、310 米\n\n";

    std::cout << "3) Dijkstra 01 → 08，经停 02 明德南楼\n";
    std::cout << map.queryDistance("01", "08", "02") << "\n";
    std::cout << "   预期: 01 → 02 → 04 → 09 → 30 → 08，5 段、385 米\n\n";

    std::string msg;
    std::cout << "4) 封路恢复演示\n";
    map.close("09", "30", msg);
    std::cout << "   " << msg << "\n";
    std::cout << "   封路后 Dijkstra 01 → 08:\n";
    std::cout << "   " << map.queryDistance("01", "08") << "\n";
    std::cout << "   预期: 改走翔宇楼，440 米\n";
    std::cout << "   封路后反向查询 08 → 01（验证双向封闭）:\n";
    std::cout << "   " << map.queryDistance("08", "01") << "\n";
    map.open("09", "30", msg);
    std::cout << "   " << msg << "\n";
    std::cout << "   恢复后 Dijkstra 01 → 08:\n";
    std::cout << "   " << map.queryDistance("01", "08") << "\n";
    std::cout << "   预期: 回到 310 米\n\n";

    std::cout << "5) 边界情况\n";
    std::cout << "   起终点相同 02 → 02 (BFS):     " << map.queryBFS("02", "02") << "\n";
    std::cout << "   预期: 0 段、0 米\n";
    std::cout << "   起终点相同 02 → 02 (distance): " << map.queryDistance("02", "02") << "\n";
    std::cout << "   无效编号 99:                   " << map.queryBFS("99", "08") << "\n";
    std::cout << "   预期: 99 为无效地点编号\n\n";

    std::cout << "=== 演示案例（测试地图 campus_map_unreachable.txt）===\n\n";
    CampusMap tmap;
    if (tmap.load("exp/exp3/data/campus_map_unreachable.txt")) {
        std::cout << "6) 测试地图 01 → 15 (BFS):     " << tmap.queryBFS("01", "15") << "\n";
        std::cout << "   测试地图 01 → 15 (distance): " << tmap.queryDistance("01", "15") << "\n";
        std::cout << "   预期: 均提示 15 不可达\n\n";
        std::cout << "   对照: 主地图 01 → 15 (distance): " << map.queryDistance("01", "15") << "\n\n";
    } else {
        std::cout << "跳过: 未找到测试地图文件\n\n";
    }
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);

    if (argc >= 2) {
        CampusMap map;
        if (!map.load(argv[1])) return 1;
        interactive(map);
        return 0;
    }

    CampusMap map;
    if (!map.load("exp/exp3/data/campus_map.txt")) {
        std::cerr << "演示模式需在仓库根目录运行（读取 exp/exp3/data/campus_map.txt）\n";
        return 1;
    }
    runDemo(map);
    return 0;
}
