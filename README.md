# DS2026 算法与数据结构课程实验

四个应用均使用 **C++17** 完成，核心数据结构调用 `mystl/` 自编库实现；标准库仅用于字符串、文件读写、计时和结果核对。

## 实验环境

- 操作系统：Windows 11
- 编译器：MSVC 19.44（Visual Studio 2022 Community，`/std:c++17`）
- 构建方式：命令行 `cl` 直接编译单个翻译单元（各实验只有 main.cpp 依赖 mystl 头文件，无链接库）

## 仓库结构

```
DS2026/
|-- README.md            本文件
|-- mystl/               自编数据结构库（头文件 + 自检入口）
+-- exp/
    |-- exp1/  main.cpp  report.pdf   表达式计算器
    |-- exp2/  main.cpp  report.pdf   Huffman 文本编解码
    |-- exp3/  main.cpp  report.pdf   中国计量大学校园导航
    +-- exp4/  main.cpp  report.pdf   百万条计量检测记录排序
```

数据文件位于 `exp/expN/data/`（由课程数据包解压合并）。随仓库提交小样本；
大规模基准 `exp/exp4/data/benchmark/` 与外排数据 `exp/exp4/data/external/`
按数据包要求保留在本地、通过 `.gitignore` 排除，不提交。
排序结果（sorted.txt）、基准输出与临时分段同样留在本地。

## mystl 自编库清单

| 头文件 | 结构 | 说明 |
| --- | --- | --- |
| `vector.h` | 向量 Vector | 动态数组，倍增扩容，支持任意位置插入/删除 |
| `list.h` | 列表 List | 带哨兵的双向链表 |
| `stack.h` | 栈 Stack | LIFO，基于自编向量（exp1 使用） |
| `queue.h` | 队列 Queue / 循环队列 CircularQueue | FIFO；BFS 使用循环队列（exp3 使用） |
| `bitmap.h` | 位图 Bitmap | 按位存储 0/1 序列（exp2 使用） |
| `binary_tree.h` | 二叉树 BinaryTree / 结点 BinNode | 四种遍历、高度、结点数（exp2 使用） |
| `search_tree.h` | BST、AVL、伸展树、红黑树、B 树 | 五种搜索树，insert/contains |
| `dict.h` | 散列表 HashTable、跳表 SkipList | 链地址法散列（装载因子 0.75 扩容）、随机层数跳表 |
| `priority_queue.h` | 完全二叉堆 BinaryHeap、左式堆 LeftistHeap | 最小堆；二叉堆支持 Floyd O(n) 建堆（exp2 使用），左式堆支持 O(log n) 合并 |
| `graph.h` | 邻接矩阵 GraphMatrix、邻接表 GraphList | BFS / Dijkstra / 堆优化 Dijkstra（exp3 使用） |

### mystl 验证入口

```bat
cl /nologo /std:c++17 /EHsc /utf-8 /Imystl mystl\selftest.cpp /Fe:selftest.exe
selftest.exe
```

11 项自检全部输出 `[PASS]` 即验证通过（向量、列表、栈、循环队列、位图、二叉树、
五种搜索树、两种字典、两种优先队列、邻接矩阵 BFS/Dijkstra/封路、邻接表堆优化 Dijkstra）。

## 构建与运行（Windows，VS 开发者命令行）

先进入 Visual Studio 2022 的 x64 开发者环境（或执行
`"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64`），
然后在 **仓库根目录** 依次执行：

```bat
:: 实验一 表达式计算器
cl /nologo /std:c++17 /EHsc /utf-8 /Imystl exp\exp1\main.cpp /Fe:exp1.exe
exp1.exe                                        rem 演示样例 + 交互模式
exp1.exe exp\exp1\data\expressions.txt          rem 逐行处理文件

:: 实验二 Huffman 文本编解码
cl /nologo /std:c++17 /EHsc /utf-8 /Imystl exp\exp2\main.cpp /Fe:exp2.exe
exp2.exe                                        rem 全部演示案例
exp2.exe exp\exp2\data\training_letters.txt exp\exp2\data\tiny_aaabbc.txt
exp2.exe -f exp\exp2\data\avalon_frequencies.txt "Dream!"

:: 实验三 校园导航
cl /nologo /std:c++17 /EHsc /utf-8 /Imystl exp\exp3\main.cpp /Fe:exp3.exe
exp3.exe                                        rem 自动演示全部验收案例
exp3.exe exp\exp3\data\campus_map.txt           rem 交互模式 bfs/distance/close/open

:: 实验四 计量检测记录排序
cl /nologo /std:c++17 /EHsc /O2 /utf-8 /Imystl exp\exp4\main.cpp /Fe:exp4.exe
exp4.exe                                        rem 小样例演示（希尔排序每趟）
exp4.exe summary exp\exp4\data\benchmark\random_1000000.txt sorted.txt
exp4.exe benchmark                              rem 九份基准（耗时较长）
```

g++/clang++ 同样可编译（`-std=c++17 -Imystl`）。

## 四个演示入口与数据路径

| 实验 | 演示入口 | 数据路径 |
| --- | --- | --- |
| exp1 | `exp1.exe`（无参：内置样例 + 交互） | `exp/exp1/data/expressions.txt` |
| exp2 | `exp2.exe`（无参：5 组演示案例） | `exp/exp2/data/training_letters.txt`、`tiny_aaabbc.txt`、`avalon_frequencies.txt` |
| exp3 | `exp3.exe`（无参：全部验收案例自动演示） | `exp/exp3/data/campus_map.txt`、`campus_map_unreachable.txt` |
| exp4 | `exp4.exe`（无参：小样例演示 + 统计） | `exp/exp4/data/readings_demo.txt`、`exp/exp4/data/benchmark/*.txt`（本地） |

运行输出（sorted.txt、基准结果等）与临时分段均留在本地，不提交。

## 实验报告

每个实验目录下的 `report.pdf` 按统一发放的 Word 模板（人工智能系-实验报告模板）撰写，
报告中只包含说明关键思路的核心代码片段。
