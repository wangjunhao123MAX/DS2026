#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>

#include "vector.h"
#include "binary_tree.h"
#include "priority_queue.h"
#include "bitmap.h"

using namespace mystl;

using HuffNode = BinNode<char>; 
struct HuffItem {
    long long weight;      
    unsigned seq;         
    HuffNode* node;
};

struct HuffCmp {
    bool operator()(const HuffItem& a, const HuffItem& b) const {
        if (a.weight != b.weight) return a.weight < b.weight;
        return a.seq < b.seq; 
    }
};
static std::string toLowerFiltered(const std::string& s) {
    std::string r;
    for (char c : s) {
        if (std::isalpha(static_cast<unsigned char>(c)))
            r.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return r;
}
static void countFreq(const std::string& corpus, long long freq[26]) {
    for (int i = 0; i < 26; ++i) freq[i] = 0;
    for (char c : corpus)
        if (std::isalpha(static_cast<unsigned char>(c)))
            ++freq[std::tolower(static_cast<unsigned char>(c)) - 'a'];
}

static bool readFreqFile(const std::string& path, long long freq[26]) {
    for (int i = 0; i < 26; ++i) freq[i] = 0;
    std::ifstream fin(path);
    if (!fin) return false;
    std::string line;
    int lines = 0;
    while (std::getline(fin, line)) {
        std::istringstream is(line);
        char ch; long long f;
        if (is >> ch >> f && ch >= 'a' && ch <= 'z') {
            freq[ch - 'a'] = f;
            ++lines;
        }
    }
    return lines > 0;
}

static bool readWholeFile(const std::string& path, std::string& content) {
    std::ifstream fin(path);
    if (!fin) return false;
    std::ostringstream ss;
    ss << fin.rdbuf();
    content = ss.str();
    return true;
}

static HuffNode* buildHuffmanTree(const long long freq[26]) {
    BinaryHeap<HuffItem, HuffCmp> pq;
    unsigned seq = 0;
    int leafCount = 0;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            HuffNode* leaf = new HuffNode(static_cast<char>('a' + i));
            pq.insert(HuffItem{freq[i], seq++, leaf});
            ++leafCount;
        }
    }
    if (leafCount == 0) return nullptr;      
    if (leafCount == 1) return pq.extractMin().node; 
    while (pq.size() > 1) {
        HuffItem a = pq.extractMin();
        HuffItem b = pq.extractMin();
        HuffNode* merged = new HuffNode('\0', a.node, b.node);
        pq.insert(HuffItem{a.weight + b.weight, seq++, merged});
    }
    return pq.extractMin().node;
}
static void genCodes(HuffNode* n, std::string prefix, std::string codes[26]) {
    if (!n) return;
    if (!n->left && !n->right) {         
        if (n->val == '\0') return;
        codes[n->val - 'a'] = prefix.empty() ? "0" : prefix;
        return;
    }
    genCodes(n->left,  prefix + "0", codes);
    genCodes(n->right, prefix + "1", codes);
}
static bool encodeText(const std::string& text, const std::string codes[26],
                       Bitmap& bits, char& missing) {
    bits.clear();
    for (char c : text) {
        const std::string& code = codes[c - 'a'];
        if (code.empty()) { missing = c; return false; } 
        bits.putCode(code);
    }
    return true;
}
static std::string decodeBits(const Bitmap& bits, HuffNode* root) {
    std::string out;
    if (!root) return out;
    if (!root->left && !root->right) { 
        for (std::size_t i = 0; i < bits.size(); ++i) out.push_back(root->val);
        return out;
    }
    HuffNode* cur = root;
    for (std::size_t i = 0; i < bits.size(); ++i) {
        cur = bits.test(i) ? cur->right : cur->left;
        if (!cur) break;                   
        if (!cur->left && !cur->right) {  
            out.push_back(cur->val);
            cur = root;
        }
    }
    return out;
}
static void runCase(const std::string& title, const long long freq[26],
                    const std::string& rawText, std::ostream& os) {
    os << "======== " << title << " ========\n";
    long long total = 0;
    int distinct = 0;
    os << "-- 字母频数（仅列出 > 0 项）--\n";
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            os << static_cast<char>('a' + i) << " " << freq[i] << "\n";
            total += freq[i];
            ++distinct;
        }
    }
    os << "频数总计 " << total << "，不同字母 " << distinct << " 个\n";
    if (total == 0) {
        os << "-- 空语料：无法构建 Huffman 树，请提供包含英文字母的语料 --\n\n";
        return;
    }

    HuffNode* root = buildHuffmanTree(freq);
    BinaryTree<char> tree(root); 
    std::string codes[26];
    genCodes(root, "", codes);
    os << "-- 码表（字母 频数 码字）--\n";
    long long payload = 0; 
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            os << static_cast<char>('a' + i) << " " << freq[i] << " " << codes[i] << "\n";
            payload += freq[i] * static_cast<long long>(codes[i].size());
        }
    }
    os << "按本码表编码全部 " << total << " 个字母的有效载荷: " << payload << " 位\n";
    std::string text = toLowerFiltered(rawText);
    os << "-- 编码 --\n";
    os << "待编码文本（过滤转小写后）: " << text << "\n";
    Bitmap bits;
    char missing = '\0';
    if (!encodeText(text, codes, bits, missing)) {
        os << "编码错误: 字母 '" << missing << "' 未被码表收录，无法编码\n\n";
        return;
    }
    os << "编码位串: " << bits.toString() << "\n";
    os << "有效位数: " << bits.size() << "\n";
    std::string decoded = decodeBits(bits, root);
    os << "-- 解码 --\n";
    os << "解码文本: " << decoded << "\n";
    os << "回验: " << (decoded == text ? "一致，解码正确恢复原文" : "不一致！") << "\n\n";
}

static void runWithCorpus(const std::string& title, const std::string& corpus,
                          const std::string& rawText, std::ostream& os) {
    long long freq[26];
    countFreq(corpus, freq);
    runCase(title, freq, rawText, os);
}

static void runDemo(std::ostream& os) {
    const std::string dataDir = "exp/exp2/data/";
    std::string content;


    if (readWholeFile(dataDir + "tiny_aaabbc.txt", content)) {
        std::string text = toLowerFiltered(content);
        runWithCorpus("案例1 语料 aaabbc，编码 aaabbc（验收算例）", content, text, os);
    } else {
        runWithCorpus("案例1 语料 aaabbc，编码 aaabbc（内置数据）", "aaabbc", "aaabbc", os);
    }

    long long freq[26];
    if (readFreqFile(dataDir + "avalon_frequencies.txt", freq)) {
        runCase("案例2 演讲码表（Yale Avalon 参考频数），编码 Dream!", freq, "Dream!", os);
    } else {
        os << "======== 案例2 跳过：未找到 avalon_frequencies.txt ========\n\n";
    }

    runWithCorpus("案例3 单字母语料 aaaa，编码 aa", "aaaa", "aa", os);
    runWithCorpus("案例4a 空语料（无字母）", "12345 !@#", "abc", os);
    runWithCorpus("案例4b 语料 aaabbc，编码含未收录字母 z 的文本", "aaabbc", "abz", os);
    if (readWholeFile(dataDir + "training_letters.txt", content)) {
        std::string text = "a quiet lab where every measurement can be checked";
        runWithCorpus("案例5 练习语料 training_letters.txt 统计并编解码", content, text, os);
    } else {
        os << "======== 案例5 跳过：未找到 training_letters.txt ========\n\n";
    }
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);

    if (argc >= 4 && std::string(argv[1]) == "-f") {
        long long freq[26];
        if (!readFreqFile(argv[2], freq)) {
            std::cerr << "无法读取频数文件: " << argv[2] << "\n";
            return 1;
        }
        runCase("频数文件建树: " + std::string(argv[2]), freq, argv[3], std::cout);
        return 0;
    }

    if (argc >= 2) {
        std::string corpus, text;
        if (!readWholeFile(argv[1], corpus)) {
            std::cerr << "无法读取语料文件: " << argv[1] << "\n";
            return 1;
        }
        if (argc >= 3) {
            if (!readWholeFile(argv[2], text)) {
                std::cerr << "无法读取待编码文本文件: " << argv[2] << "\n";
                return 1;
            }
        } else {
            text = corpus;
        }
        runWithCorpus("语料文件: " + std::string(argv[1]), corpus, text, std::cout);
        return 0;
    }
    runDemo(std::cout);
    return 0;
}
