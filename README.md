# Seqlist

使用 C++ 模板实现的动态顺序表（Sequence List），通过抽象基类定义线性表接口，并由 SeqList<T> 提供基于动态数组的实现。

## 项目结构

    Seqlist/
    ├── README.md
    └── Seqlist/
        ├── LinearList.h   # 线性表抽象接口
        ├── SeqList.h      # 顺序表模板类及实现
        └── Seqlist.cpp    # 示例程序

## 功能

- 查询容量和当前长度
- 按值查找、按位置定位
- 获取和修改指定位置的元素
- 在指定位置插入元素
- 删除指定位置的元素并返回被删除值
- 判断顺序表是否为空或已满
- 输入和输出顺序表
- 容量不足时自动扩容
- 拷贝构造和赋值运算符，执行深拷贝

## 下标约定

所有对外的位置参数统一采用**从 1 开始**的逻辑位置：

- Insert(1, x)：在表头插入
- Insert(Length() + 1, x)：在表尾追加
- Remove(1, x)：删除第一个元素
- getData(1, x)：读取第一个元素
- Search(x)：找到时返回元素位置，未找到返回 0
- Locate(i)：位置有效时返回 i，无效时返回 0

内部数组下标从 0 开始；空表时 last == -1。

## 编译运行

需要支持 C++11 的编译器：

    g++ -std=c++11 -Wall -Wextra -pedantic Seqlist/Seqlist.cpp -o seqlist
    ./seqlist

## 复杂度

设当前元素个数为 n：

| 操作 | 时间复杂度 |
|---|---:|
| Size / Length / IsEmpty / IsFull | O(1) |
| Locate / getData / setData | O(1) |
| Search | O(n) |
| Insert / Remove | O(n) |
| 扩容 | O(n) |
| 拷贝构造 / 赋值 | O(n) |

插入时如果容量不足，顺序表会将容量扩大为原来的两倍。普通追加操作在均摊意义下为 O(1)。

## 内存管理说明

顺序表使用 new[] 分配数组，并使用 delete[] 释放。拷贝构造函数和赋值运算符均复制元素到独立数组，避免浅拷贝造成的重复释放和悬空指针问题。
