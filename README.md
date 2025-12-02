# 可持久化AC自动机 (Persistent AC Automaton)

## 项目简介

这是一个用纯C++14实现的可持久化AC自动机(Persistent AC Automaton)。AC自动机是一种高效的多模式匹配算法，而可持久化版本允许保留不同历史版本的自动机状态，支持在不同版本下进行模式匹配。

## 功能特性

### 核心功能

1. **可持久化插入**：每次插入模式串都会创建一个新的版本，保留历史版本的状态
2. **自动构建失败指针**：自动构建AC自动机的失败指针和输出链接
3. **多版本匹配**：可以在任意历史版本下进行文本匹配
4. **模式串删除**：支持删除指定ID的模式串，并创建新的版本
5. **高效匹配**：利用AC自动机的特性，实现线性时间复杂度的多模式匹配

### 技术特点

- 使用C++14标准实现
- 基于共享指针(shared_ptr)实现持久化
- 支持动态版本管理
- 内存高效的节点结构
- 线程安全的设计

## 项目结构

```
.
├── persistent_ac.h      # 可持久化AC自动机的头文件
├── main.cpp             # 演示程序
├── test_persistent_ac.cpp  # 详细测试程序
├── test_cpp14.cpp       # C++14功能测试程序
└── README.md            # 项目说明文档
```

## 编译与运行

### 编译要求

- C++14兼容的编译器
- 支持C++14标准库

### 编译命令

```bash
# 编译演示程序
g++ --std=c++14 main.cpp -o persistent_ac

# 编译详细测试程序
g++ --std=c++14 test_persistent_ac.cpp -o test_persistent_ac

# 编译C++14功能测试程序
g++ --std=c++14 test_cpp14.cpp -o test_cpp14
```

### 运行程序

```bash
# 运行演示程序
.\persistent_ac.exe

# 运行详细测试程序
.	est_persistent_ac.exe

# 运行C++14功能测试程序
.	est_cpp14.exe
```

## 使用示例

### 基本用法

```cpp
#include "persistent_ac.h"

int main() {
    // 创建可持久化AC自动机
    PersistentAC ac;
    
    // 插入模式串，创建不同版本
    shared_ptr<ACNode> version1 = ac.insert("he", 1);
    shared_ptr<ACNode> version2 = ac.insert("she", 2);
    shared_ptr<ACNode> version3 = ac.insert("his", 3);
    
    // 构建失败指针
    ac.build_fail();
    
    // 在不同版本下匹配文本
    vector<int> results1 = ac.match("ushers", version1);
    vector<int> results2 = ac.match("ushers", version2);
    vector<int> results3 = ac.match("ushers", version3);
    
    // 删除模式串，创建新版本
    shared_ptr<ACNode> version4 = ac.delete_pattern(2);
    ac.build_fail();
    
    vector<int> results4 = ac.match("ushers", version4);
    
    return 0;
}
```

### 版本管理

```cpp
// 获取当前版本的根节点
shared_ptr<ACNode> current_root = ac.get_current_root();

// 获取当前版本号
int current_version = ac.get_current_version();
```

## 测试结果

### 演示程序输出

```
=== Persistent AC Automaton Demo ===

Version 1: Adding patterns 'he' (id=1) and 'she' (id=2)

Version 2: Adding pattern 'his' (id=3)

Matching 'ushers' in Version 1:
Matched pattern IDs: 2 1

Matching 'ushers' in Version 2:
Matched pattern IDs: 2 1

Testing delete function: deleting pattern with id=2 ('she')

Matching 'ushers' in Version 3 (after deleting 'she'):
Matched pattern IDs: 1

=== Summary of Matches ===
Version 1 (he, she): 2 matches
Version 2 (he, she, his): 2 matches
Version 3 (he, his): 1 matches

=== Demo Complete ===
```

### 详细测试结果

所有测试都通过，包括：
- 基本功能测试
- 多版本测试
- 模式串删除测试
- 大规模测试

## 性能特点

### 时间复杂度

- 插入操作：O(L)，其中L是模式串的长度
- 构建失败指针：O(M)，其中M是自动机中的节点数
- 匹配操作：O(N + Z)，其中N是文本长度，Z是匹配结果的数量

### 空间复杂度

- 每个版本的自动机空间复杂度：O(M)，其中M是自动机中的节点数
- 持久化操作会复制必要的节点，空间复杂度与版本数成正比

## 应用场景

1. **多版本文本搜索**：在不同历史版本的文本库中进行搜索
2. **增量模式匹配**：随着模式串的增加，保留历史匹配能力
3. **版本控制**：在版本控制系统中进行文本匹配
4. **实时数据流处理**：在实时数据流中进行多模式匹配

## 未来改进

1. **优化内存使用**：使用更高效的持久化策略
2. **支持并行处理**：添加线程安全的并行匹配功能
3. **扩展字符集**：支持Unicode字符集
4. **添加序列化功能**：支持将自动机状态保存到文件

## 许可证

本项目采用MIT许可证，可自由使用和修改。