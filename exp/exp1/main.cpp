#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cmath>
#include "stack.h" 
using mystl::Stack;
enum class ErrType { None, BadChar, MissingOperand, UnmatchedParen, DivByZero, EmptyExpr };
static const char* errName(ErrType e) {
    switch (e) {
        case ErrType::BadChar:         return "非法字符错误";
        case ErrType::MissingOperand:  return "缺操作数或运算符错误";
        case ErrType::UnmatchedParen:  return "括号不匹配错误";
        case ErrType::DivByZero:       return "除零错误";
        case ErrType::EmptyExpr:       return "空表达式";
        default:                       return "无错误";
    }
}

static std::string fmt(double v) {
    if (std::isnan(v) || std::isinf(v)) return "nan";
    if (v == std::floor(v) && std::fabs(v) < 1e15) {
        return std::to_string(static_cast<long long>(v));
    }
    // 去掉尾随 0
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.10g", v);
    return std::string(buf);
}
static bool evalExpression(const std::string& line, std::string& out, ErrType& err) {
    err = ErrType::None;
    out.clear();

    Stack<double> vals;             
    Stack<int> ops;             
    const int LPAREN = 128;
    auto prio = [](int op) {
        return (op == '+' || op == '-') ? 1 : (op == '*' || op == '/') ? 2 : 0;
    };
    auto reduceOne = [&]() -> bool {
        if (ops.empty() || vals.size() < 2) { err = ErrType::MissingOperand; return false; }
        int op = ops.top(); ops.pop();
        double b = vals.top(); vals.pop();
        double a = vals.top(); vals.pop();
        double r = 0;
        switch (op) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/':
                if (b == 0) { err = ErrType::DivByZero; return false; }
                r = a / b;
                break;
            default: err = ErrType::MissingOperand; return false;
        }
        vals.push(r);
        return true;
    };

    std::size_t i = 0, n = line.size();
    bool expectOperand = true;  
    bool anyToken = false;    
    Stack<int> negDepth;  
    while (i < n) {
        char c = line[i];
        if (c == ' ' || c == '\t' || c == '\r') { ++i; continue; }
        if (std::isdigit(static_cast<unsigned char>(c)) ||
            (c == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(line[i + 1])))) {
            std::size_t j = i;
            while (j < n && (std::isdigit(static_cast<unsigned char>(line[j])) || line[j] == '.')) ++j;
            std::string numStr = line.substr(i, j - i);
            if (numStr.find('.') != numStr.rfind('.')) { err = ErrType::BadChar; return false; }
            double v = std::strtod(numStr.c_str(), nullptr);
            while (!negDepth.empty()) { v = -v; negDepth.pop(); }
            vals.push(v);
            expectOperand = false;
            anyToken = true;
            i = j;
            continue;
        }
        if (expectOperand && (c == '+' || c == '-')) {
            if (c == '-') negDepth.push(0); 
            ++i;
            anyToken = true;
            continue;
        }

        if (c == '(') {
            if (!expectOperand) { err = ErrType::MissingOperand; return false; } 
            if (!negDepth.empty()) { negDepth.pop(); ops.push(-1); } 
            ops.push(LPAREN);
            ++i;
            anyToken = true;
            expectOperand = true;
            continue;
        }
        if (c == ')') {
            if (expectOperand && !negDepth.empty() == false) {  }
            while (true) {
                if (ops.empty()) { err = ErrType::UnmatchedParen; return false; }
                int op = ops.top();
                if (op == LPAREN) { ops.pop(); break; }
                if (op == -1) { err = ErrType::UnmatchedParen; return false; } 
                ops.pop();
                if (vals.size() < 2) { err = ErrType::MissingOperand; return false; }
                double b = vals.top(); vals.pop();
                double a = vals.top(); vals.pop();
                double r = 0;
                switch (op) {
                    case '+': r = a + b; break;
                    case '-': r = a - b; break;
                    case '*': r = a * b; break;
                    case '/':
                        if (b == 0) { err = ErrType::DivByZero; return false; }
                        r = a / b; break;
                    default: err = ErrType::MissingOperand; return false;
                }
                vals.push(r);
            }
            if (!ops.empty() && ops.top() == -1) {
                ops.pop();
                if (vals.empty()) { err = ErrType::MissingOperand; return false; }
                double v = vals.top(); vals.pop();
                vals.push(-v);
            }
            while (!negDepth.empty()) {
                if (vals.empty()) { err = ErrType::MissingOperand; return false; }
                double v = vals.top(); vals.pop();
                vals.push(-v);
                negDepth.pop();
            }
            if (vals.empty()) { err = ErrType::MissingOperand; return false; } 
            expectOperand = false;
            ++i;
            continue;
        }
        if (!expectOperand && (c == '+' || c == '-' || c == '*' || c == '/')) {
            if (!negDepth.empty()) { err = ErrType::BadChar; return false; } 
            while (!ops.empty() && ops.top() != LPAREN && ops.top() != -1 &&
                   prio(ops.top()) >= prio(c)) {
                int op = ops.top(); ops.pop();
                if (vals.size() < 2) { err = ErrType::MissingOperand; return false; }
                double b = vals.top(); vals.pop();
                double a = vals.top(); vals.pop();
                double r = 0;
                switch (op) {
                    case '+': r = a + b; break;
                    case '-': r = a - b; break;
                    case '*': r = a * b; break;
                    case '/':
                        if (b == 0) { err = ErrType::DivByZero; return false; }
                        r = a / b; break;
                    default: err = ErrType::MissingOperand; return false;
                }
                vals.push(r);
            }
            ops.push(c);
            expectOperand = true;
            anyToken = true;
            ++i;
            continue;
        }

        if (expectOperand) {
            err = (std::isalpha(static_cast<unsigned char>(c))) ? ErrType::BadChar
                                                                : ErrType::MissingOperand;
        } else {
            err = (std::isalpha(static_cast<unsigned char>(c)) || std::isdigit(static_cast<unsigned char>(c)))
                      ? ErrType::BadChar : ErrType::MissingOperand;
        }
        return false;
    }
    if (!anyToken) { err = ErrType::EmptyExpr; return false; }
    if (!negDepth.empty()) { err = ErrType::MissingOperand; return false; } 
    if (expectOperand) { err = ErrType::MissingOperand; return false; } 
    while (!ops.empty()) {
        int op = ops.top();
        if (op == LPAREN) { err = ErrType::UnmatchedParen; return false; }
        if (op == -1) { err = ErrType::UnmatchedParen; return false; }
        ops.pop();
        if (vals.size() < 2) { err = ErrType::MissingOperand; return false; }
        double b = vals.top(); vals.pop();
        double a = vals.top(); vals.pop();
        double r = 0;
        switch (op) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/':
                if (b == 0) { err = ErrType::DivByZero; return false; }
                r = a / b; break;
            default: err = ErrType::MissingOperand; return false;
        }
        vals.push(r);
    }

    if (vals.size() != 1) { err = ErrType::MissingOperand; return false; }
    out = fmt(vals.top());
    return true;
}

static void processLine(const std::string& line, std::ostream& os) {
    bool blank = true;
    for (char c : line) if (c != ' ' && c != '\t' && c != '\r') { blank = false; break; }
    if (blank) return;

    std::string out;
    ErrType err;
    if (evalExpression(line, out, err)) {
        os << out << "\n";
    } else {
        os << errName(err) << "\n";
    }
}

static void runDemo(std::ostream& os) {
    os << "=== 演示样例 ===\n";
    const char* cases[] = {
        "2 + 3 * (4 - 1)",   
        "8 / 4 / 2",       
        "10.5 + 0.5",     
        "1 / (2 - 2)",     
        "(1 + 2",           
        "3 +",              
        "2 + a",             
        "2 * -(3 + 4)",     
    };
    for (const char* s : cases) {
        std::string out; ErrType err;
        std::string line(s);
        os << "输入: " << line << "\n";
        if (evalExpression(line, out, err)) os << "输出: " << out << "\n";
        else os << "输出: " << errName(err) << "\n";
        os << "\n";
    }
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);

    if (argc >= 2) {
        std::ifstream fin(argv[1]);
        if (!fin) {
            std::cerr << "无法打开文件: " << argv[1] << "\n";
            return 1;
        }
        std::string line;
        while (std::getline(fin, line)) processLine(line, std::cout);
        return 0;
    }
    runDemo(std::cout);

    std::cout << "=== 交互模式（每行一条表达式，Ctrl+Z 回车结束）===\n";
    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;
        bool blank = true;
        for (char c : line) if (c != ' ' && c != '\t' && c != '\r') { blank = false; break; }
        if (blank) continue;
        processLine(line, std::cout);
    }
    std::cout << "再见。\n";
    return 0;
}
