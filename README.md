DS2026 数据结构实验
编译器：GCC / G++，标准 C++17

实验一：中缀表达式求值（自行实现栈）
编译命令：
g++ -std=c++17 mystl/stack.hpp exp/exp1/main.cpp -o exp1

运行：
./exp1

功能：
1. 支持整数、小数、括号、+ - * /
2. 异常捕获：括号不匹配、除零、非法字符、缺少操作数
3. 交互输入，输入 exit 退出

自制容器：mystl::Stack

## 实验二 Huffman文本编解码
**自制数据结构**
- mystl/binary_tree.hpp   Huffman树结点与树销毁函数
- mystl/priority_queue.hpp 完全二叉最小堆（优先级队列）
- mystl/bitmap.hpp        自编位图BitMap，存储比特流

编译命令（仓库根目录执行）
```bash
g++ -std=c++17 mystl/binary_tree.hpp mystl/priority_queue.hpp mystl/bitmap.hpp exp/exp2/main.cpp -o exp2
