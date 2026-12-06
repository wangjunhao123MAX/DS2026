#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cmath>
#include <chrono>
#include <algorithm>

#include "vector.h"

using namespace mystl;
using Clock = std::chrono::steady_clock;

struct Record {
    int id;       
    int station;  
    int err;      
};

static inline int absErr(const Record& r) { return r.err < 0 ? -r.err : r.err; }

struct Stats {
    long long cmp = 0; 
    long long moves = 0; 
};


static inline bool lessAbs(const Record& a, const Record& b, Stats& st) {
    ++st.cmp;
    return absErr(a) < absErr(b);
}

static void insertionSort(Vector<Record>& v, Stats& st) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        Record cur = v[i]; 
        std::size_t j = i;
        while (j > 0 && lessAbs(cur, v[j - 1], st)) {
            v[j] = v[j - 1]; ++st.moves; 
            --j;
        }
        if (j != i) { v[j] = cur; ++st.moves; }
    }
}

static void shellSort(Vector<Record>& v, Stats& st) {
    std::size_t n = v.size();

    Vector<std::size_t> incs;
    for (std::size_t h = 1; h < n; h = 2 * h + 1) incs.push_back(h); 
    for (std::size_t k = incs.size(); k-- > 0;) {
        std::size_t h = incs[k];
        for (std::size_t i = h; i < n; ++i) {
            Record cur = v[i];
            std::size_t j = i;
            while (j >= h && lessAbs(cur, v[j - h], st)) {
                v[j] = v[j - h]; ++st.moves;
                j -= h;
            }
            if (j != i) { v[j] = cur; ++st.moves; }
        }
    }
}

static void quickSortRec(Vector<Record>& v, int lo, int hi, Stats& st) {
    const int CUTOFF = 16; 
    while (hi - lo >= CUTOFF) {
        int mid = lo + (hi - lo) / 2;
        if (lessAbs(v[mid], v[lo], st)) { std::swap(v[lo], v[mid]); st.moves += 3; }
        if (lessAbs(v[hi], v[lo], st))  { std::swap(v[lo], v[hi]);  st.moves += 3; }
        if (lessAbs(v[hi], v[mid], st)) { std::swap(v[mid], v[hi]); st.moves += 3; }
        int pivotKey = absErr(v[mid]); 
        int lt = lo, i = lo, gt = hi;
        while (i <= gt) {
            int key = absErr(v[i]);
            ++st.cmp; 
            if (key < pivotKey) {
                if (i != lt) { std::swap(v[i], v[lt]); st.moves += 3; }
                ++lt; ++i;
            } else if (key > pivotKey) {
                ++st.cmp; 
                std::swap(v[i], v[gt]); st.moves += 3;
                --gt;
            } else {
                ++st.cmp; 
                ++i;
            }
        }
        if (lt - lo < hi - gt) {
            quickSortRec(v, lo, lt - 1, st);
            lo = gt + 1;
        } else {
            quickSortRec(v, gt + 1, hi, st);
            hi = lt - 1;
        }
    }
    if (hi > lo) {
        for (int i = lo + 1; i <= hi; ++i) {
            Record cur = v[i];
            int j = i;
            while (j > lo && lessAbs(cur, v[j - 1], st)) {
                v[j] = v[j - 1]; ++st.moves;
                --j;
            }
            if (j != i) { v[j] = cur; ++st.moves; }
        }
    }
}
static void quickSort(Vector<Record>& v, Stats& st) {
    if (v.size() < 2) return;
    quickSortRec(v, 0, static_cast<int>(v.size()) - 1, st);
}
static void mergeSortRec(Vector<Record>& v, Vector<Record>& tmp,
                         std::size_t lo, std::size_t hi, Stats& st) {
    if (hi - lo <= 1) return;
    std::size_t mid = lo + (hi - lo) / 2;
    mergeSortRec(v, tmp, lo, mid, st);
    mergeSortRec(v, tmp, mid, hi, st);
    if (!lessAbs(v[mid], v[mid - 1], st)) return;
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (lessAbs(v[j], v[i], st)) { tmp[k++] = v[j++]; }
        else                          { tmp[k++] = v[i++]; }
        ++st.moves;
    }
    while (i < mid) { tmp[k++] = v[i++]; ++st.moves; }
    while (j < hi)  { tmp[k++] = v[j++]; ++st.moves; }
    for (std::size_t t = lo; t < hi; ++t) { v[t] = tmp[t]; ++st.moves; }
}
static void mergeSort(Vector<Record>& v, Vector<Record>& tmp, Stats& st) {
    if (v.size() < 2) return;
    mergeSortRec(v, tmp, 0, v.size(), st);
}

static void siftDown(Vector<Record>& v, std::size_t i, std::size_t n, Stats& st) {
    while (true) {
        std::size_t m = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && lessAbs(v[m], v[l], st)) m = l;
        if (r < n && lessAbs(v[m], v[r], st)) m = r;
        if (m == i) break;
        std::swap(v[i], v[m]); st.moves += 3;
        i = m;
    }
}
static void heapSort(Vector<Record>& v, Stats& st) {
    std::size_t n = v.size();
    if (n < 2) return;
    for (std::size_t i = n / 2; i-- > 0;) siftDown(v, i, n, st); 
    for (std::size_t end = n; end-- > 1;) {  
        std::swap(v[0], v[end]); st.moves += 3;
        siftDown(v, 0, end, st);
    }
}

static bool locateData(const std::string& rel, std::string& found) {
    const char* roots[] = {
        "exp/exp4/data/",             
        "../DS2026_本地数据/",        
    };
    for (const char* r : roots) {
        std::string p = std::string(r) + rel;
        std::ifstream probe(p);
        if (probe) { found = p; return true; }
    }
    return false;
}

static bool readRecords(const std::string& path, Vector<Record>& recs, int& n) {
    std::ifstream fin(path);
    if (!fin) { std::cerr << "无法打开数据文件: " << path << "\n"; return false; }
    fin >> n;
    recs.clear();
    recs.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        Record r;
        fin >> r.id >> r.station >> r.err;
        recs.push_back(r);
    }
    if (static_cast<int>(recs.size()) != n) {
        std::cerr << "警告: 表头记录数与实际行数不一致\n";
    }
    return true;
}

static bool verifySorted(const Vector<Record>& orig, const Vector<Record>& sorted) {
    if (orig.size() != sorted.size()) return false;
    for (std::size_t i = 1; i < sorted.size(); ++i)
        if (absErr(sorted[i - 1]) > absErr(sorted[i])) return false;
    Vector<int> cntA(orig.size() + 1, 0), cntB(sorted.size() + 1, 0);
    for (std::size_t i = 0; i < orig.size(); ++i) {
        if (orig[i].id < 1 || orig[i].id > (int)orig.size()) return false;
        ++cntA[orig[i].id];
        if (sorted[i].id < 1 || sorted[i].id > (int)sorted.size()) return false;
        ++cntB[sorted[i].id];
    }
    for (std::size_t i = 1; i <= orig.size(); ++i)
        if (cntA[i] != cntB[i]) return false;
    return true;
}
struct Summary {
    int p50, p95, p99, maxAbs, out;
};
static Summary summarize(const Vector<Record>& sorted) {
    Summary s;
    long long n = static_cast<long long>(sorted.size());
    auto quantile = [&](double p) {
        long long rank = static_cast<long long>(std::ceil(p * n)); 
        if (rank < 1) rank = 1;
        if (rank > n) rank = n;
        return absErr(sorted[static_cast<std::size_t>(rank - 1)]);
    };
    s.p50 = quantile(0.50);
    s.p95 = quantile(0.95);
    s.p99 = quantile(0.99);
    s.maxAbs = n > 0 ? absErr(sorted[n - 1]) : 0;
    s.out = 0;
    for (long long i = 0; i < n; ++i)
        if (absErr(sorted[i]) > 100) ++s.out; 
    return s;
}
static bool writeSorted(const std::string& path, const Vector<Record>& sorted) {
    std::ofstream fout(path);
    if (!fout) { std::cerr << "无法写出文件: " << path << "\n"; return false; }
    fout << sorted.size() << "\n";
    for (std::size_t i = 0; i < sorted.size(); ++i)
        fout << sorted[i].id << " " << sorted[i].station << " " << sorted[i].err << "\n";
    return true;
}
static void demoShellTrace(Vector<Record>& v) {
    std::size_t n = v.size();
    std::cout << "-- 希尔排序每趟结果（增量 2^k−1，序列按 |误差| 展示）--\n";
    auto showAbs = [](const Vector<Record>& a) {
        for (std::size_t i = 0; i < a.size(); ++i) std::cout << absErr(a[i]) << (i + 1 < a.size() ? " " : "");
        std::cout << "\n";
    };
    std::cout << "原始序列 |误差|: "; showAbs(v);

    Vector<std::size_t> incs;
    for (std::size_t h = 1; h < n; h = 2 * h + 1) incs.push_back(h);
    Stats st; 
    for (std::size_t k = incs.size(); k-- > 0;) {
        std::size_t h = incs[k];
        for (std::size_t i = h; i < n; ++i) {
            Record cur = v[i];
            std::size_t j = i;
            while (j >= h && lessAbs(cur, v[j - h], st)) { v[j] = v[j - h]; j -= h; }
            v[j] = cur;
        }
        std::cout << "增量 " << h << " 后 |误差|: "; showAbs(v);
    }
}

static int runDemo() {
    const std::string path = "exp/exp4/data/readings_demo.txt";
    Vector<Record> recs;
    int n = 0;
    if (!readRecords(path, recs, n)) {
        std::cerr << "演示模式需在仓库根目录运行（读取 " << path << "）\n";
        return 1;
    }
    std::cout << "=== 实验四演示：readings_demo.txt（" << n << " 条记录）===\n\n";
    Vector<Record> traceRecs = recs;
    demoShellTrace(traceRecs);
    std::cout << "\n";
    Stats st;
    Vector<Record> sorted = recs;
    shellSort(sorted, st);
    if (!verifySorted(recs, sorted)) {
        std::cerr << "校验失败：排序结果不正确\n";
        return 1;
    }
    std::cout << "-- 排序后完整清单（保留编号、工位与误差符号）--\n";
    std::cout << sorted.size() << "\n";
    for (std::size_t i = 0; i < sorted.size(); ++i)
        std::cout << sorted[i].id << " " << sorted[i].station << " " << sorted[i].err << "\n";
    std::cout << "（预期前三行: 8 / 2 2 -1 / 4 2 -2）\n\n";

    Summary s = summarize(sorted);
    std::cout << "-- 统计 --\n";
    std::cout << "P50=" << s.p50 << " P95=" << s.p95 << " P99=" << s.p99
              << " MAX=" << s.maxAbs << " OUT=" << s.out << "\n";
    std::cout << "（预期 P50=4、P95=8、P99=8、MAX=8、OUT=0）\n";
    return 0;
}

static int runSummary(const std::string& inPath, const std::string& outPath) {
    Vector<Record> recs;
    int n = 0;
    auto t0 = Clock::now();
    if (!readRecords(inPath, recs, n)) return 1;
    auto t1 = Clock::now();
    double readMs = std::chrono::duration<double, std::milli>(t1 - t0).count();

    Stats st;
    Vector<Record> sorted = recs;
    t0 = Clock::now();
    shellSort(sorted, st);       
    t1 = Clock::now();
    double sortMs = std::chrono::duration<double, std::milli>(t1 - t0).count();

    bool ok = verifySorted(recs, sorted); 
    Summary s = summarize(sorted);

    std::cout << "=== 汇总: " << inPath << " ===\n";
    std::cout << "记录数 n = " << sorted.size() << "（读取 " << std::fixed
              << std::setprecision(1) << readMs << " ms，希尔排序 " << sortMs
              << " ms，比较 " << st.cmp << " 次，搬移 " << st.moves << " 次）\n";
    std::cout << "排序校验: " << (ok ? "通过（|误差| 非降且记录保全）" : "失败！") << "\n";
    std::cout << "P50=" << s.p50 << " P95=" << s.p95 << " P99=" << s.p99
              << " MAX=" << s.maxAbs << " OUT=" << s.out << "\n";

    if (!outPath.empty()) {
        if (writeSorted(outPath, sorted))
            std::cout << "完整排序清单已写出: " << outPath << "（留在本地，不提交）\n";
    }
    return ok ? 0 : 1;
}

struct BenchResult {
    std::string algo;
    long long cmp, moves;
    double medianMs;
};

static BenchResult runOnce(const std::string& algo, const Vector<Record>& orig,
                           Vector<Record>& work, Vector<Record>& tmp) {
    Stats st;
    work = orig; 
    auto t0 = Clock::now();
    if      (algo == "insertion") insertionSort(work, st);
    else if (algo == "shell")     shellSort(work, st);
    else if (algo == "quick")     quickSort(work, st);
    else if (algo == "merge")     mergeSort(work, tmp, st);
    else if (algo == "heap")      heapSort(work, st);
    auto t1 = Clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    return BenchResult{algo, st.cmp, st.moves, ms};
}

static int runBenchmark() {
    std::string benchDir;
    if (!locateData("benchmark/random_10000.txt", benchDir)) {
        std::cerr << "未找到基准数据（exp/exp4/data/benchmark/ 或 ../DS2026_本地数据/benchmark/）\n";
        return 1;
    }
    benchDir = benchDir.substr(0, benchDir.rfind("random_10000.txt"));
    const std::string dir = benchDir;
    const int scales[] = {10000, 100000, 1000000};
    const char* arrangements[][2] = {
        {"random",        "乱序"},
        {"nearly_sorted", "近乎有序"},
        {"by_station",    "按工位分段有序"},
    };

    std::cout << "=== 九份基准（每组计时 3 次取中位数；读文件/复制/校验/打印在计时外）===\n";
    std::cout << std::left << std::setw(10) << "规模" << std::setw(18) << "排列"
              << std::setw(11) << "算法" << std::setw(14) << "比较次数"
              << std::setw(14) << "搬移次数" << std::setw(14) << "中位耗时(ms)"
              << "校验\n";
    std::cout << std::string(85, '-') << "\n";

    Vector<Record> orig, work, tmp;
    for (int scale : scales) {
        for (auto& arr : arrangements) {
            std::string path = dir + std::string(arr[0]) + "_" + std::to_string(scale) + ".txt";
            int n = 0;
            if (!readRecords(path, orig, n)) {
                std::cout << "跳过（缺文件）: " << path << "\n";
                continue;
            }
            tmp = Vector<Record>(orig.size()); 

            Vector<std::string> algos;
            if (scale == 10000) algos.push_back("insertion");
            algos.push_back("shell");
            algos.push_back("quick");
            algos.push_back("merge");
            algos.push_back("heap");

            for (std::size_t ai = 0; ai < algos.size(); ++ai) {
                const std::string& algo = algos[ai];
                double times[3];
                BenchResult last{algo, 0, 0, 0};
                for (int r = 0; r < 3; ++r) { 
                    last = runOnce(algo, orig, work, tmp);
                    times[r] = last.medianMs;
                }
                std::sort(times, times + 3);
                double med = times[1];
                bool ok = verifySorted(orig, work);

                std::cout << std::left << std::setw(10) << scale
                          << std::setw(16) << arr[1]
                          << std::setw(11) << algo
                          << std::setw(14) << last.cmp
                          << std::setw(14) << last.moves
                          << std::setw(16) << std::fixed << std::setprecision(2) << med
                          << (ok ? "通过" : "失败") << "\n";
            }
            std::cout << "\n";
        }
    }

    std::cout << "=== 100 万条汇总（random_1000000.txt）===\n";
    int n = 0;
    if (readRecords(dir + "random_1000000.txt", orig, n)) {
        Vector<Record> sorted = orig;
        Stats st;
        shellSort(sorted, st);
        Summary s = summarize(sorted);
        std::cout << "P50=" << s.p50 << " P95=" << s.p95 << " P99=" << s.p99
                  << " MAX=" << s.maxAbs << " OUT=" << s.out << "\n";
        std::cout << "（参考值 P50=41、P95=115、P99=156、MAX=1332、OUT=88122）\n";
    }
    return 0;
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (argc >= 2 && std::string(argv[1]) == "benchmark") return runBenchmark();

    if (argc >= 3 && std::string(argv[1]) == "summary") {
        std::string out = (argc >= 4) ? argv[3] : "";
        return runSummary(argv[2], out);
    }

    return runDemo();
}
