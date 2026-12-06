// mystl/bitmap.h —— 自编位图
// 课程：算法与数据结构 DS2026
// 说明：以 unsigned char 数组按位存储 0/1 序列，支持置位、取位、拼接码字、
//       输出 0/1 位串与有效位数。exp2 用位图保存 Huffman 编码结果。
#pragma once
#include <string>
#include "vector.h"

namespace mystl {

class Bitmap {
public:
    Bitmap() : bits_(0) {}

    // 在末尾追加一个比特
    void put(bool b) {
        if (bits_ == buf_.size() * 8) buf_.push_back(0);
        set(bits_, b);
        ++bits_;
    }

    // 在末尾追加一段码字（字符串 "0101"，高位在前）
    void putCode(const std::string& code) {
        for (char c : code) put(c == '1');
    }

    // 读取第 i 位（0 起）
    bool test(std::size_t i) const {
        if (i >= bits_) return false;
        return (buf_[i / 8] >> (i % 8)) & 1;
    }

    void set(std::size_t i, bool b) {
        unsigned char& byte = buf_[i / 8];
        unsigned char mask = static_cast<unsigned char>(1u << (i % 8));
        if (b) byte |= mask;
        else   byte &= static_cast<unsigned char>(~mask);
    }

    std::size_t size() const { return bits_; }       // 有效位数
    bool empty() const { return bits_ == 0; }
    void clear() { buf_.clear(); bits_ = 0; }

    // 转成 "0101..." 字符串（调试与输出）
    std::string toString() const {
        std::string s;
        s.reserve(bits_);
        for (std::size_t i = 0; i < bits_; ++i) s.push_back(test(i) ? '1' : '0');
        return s;
    }

    // 字节数（存储占用）
    std::size_t bytes() const { return buf_.size(); }

private:
    Vector<unsigned char> buf_;
    std::size_t bits_;
};

} // namespace mystl
