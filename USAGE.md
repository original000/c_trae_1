# 可持久化AC自动机使用说明

## 快速开始

### 1. 包含头文件

```cpp
#include "persistent_ac.h"
```

### 2. 创建AC自动机实例

```cpp
PersistentAC ac;
```

### 3. 插入模式串

每次插入模式串都会创建一个新的版本：

```cpp
// 插入模式串 "he"，ID为1
shared_ptr<ACNode> version1 = ac.insert("he", 1);

// 插入模式串 "she"，ID为2
shared_ptr<ACNode> version2 = ac.insert("she", 2);

// 插入模式串 "his"，ID为3
shared_ptr<ACNode> version3 = ac.insert("his", 3);
```

### 4. 构建失败指针

在进行匹配之前，需要构建失败指针：

```cpp
ac.build_fail();
```

### 5. 进行匹配

可以在任意版本下进行匹配：

```cpp
// 在版本1下匹配文本 "ushers"
vector<int> results1 = ac.match("ushers", version1);

// 在版本2下匹配文本 "ushers"
vector<int> results2 = ac.match("ushers", version2);

// 在版本3下匹配文本 "ushers"
vector<int> results3 = ac.match("ushers", version3);
```

### 6. 删除模式串

删除指定ID的模式串会创建一个新的版本：

```cpp
// 删除ID为2的模式串
shared_ptr<ACNode> version4 = ac.delete_pattern(2);

// 重新构建失败指针
ac.build_fail();

// 在新版本下匹配
vector<int> results4 = ac.match("ushers", version4);
```

## API参考

### 类：PersistentAC

#### 成员函数

1. **insert(const string& pattern, int id)**
   - 插入模式串
   - 参数：
     - pattern：要插入的模式串
     - id：模式串的唯一标识符
   - 返回值：新版本的根节点

2. **build_fail()**
   - 构建AC自动机的失败指针和输出链接
   - 无参数，无返回值

3. **match(const string& text, shared_ptr<ACNode> version_root = nullptr)**
   - 在指定版本下匹配文本
   - 参数：
     - text：要匹配的文本
     - version_root：版本根节点（可选，默认为当前版本）
   - 返回值：匹配到的模式串ID列表

4. **delete_pattern(int id)**
   - 删除指定ID的模式串
   - 参数：
     - id：要删除的模式串ID
   - 返回值：新版本的根节点

5. **get_current_root()**
   - 获取当前版本的根节点
   - 无参数
   - 返回值：当前版本的根节点

6. **get_current_version()**
   - 获取当前版本号
   - 无参数
   - 返回值：当前版本号

### 结构体：ACNode

#### 成员变量

1. **children**：子节点映射，键为字符，值为子节点指针
2. **fail**：失败指针
3. **output**：输出链接
4. **id**：节点ID
5. **is_end**：是否是模式串的结尾
6. **pattern_ids**：以该节点结尾的模式串ID列表
7. **version**：版本号

## 示例程序

### 完整示例

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "persistent_ac.h"

using namespace std;

int main() {
    // 创建AC自动机
    PersistentAC ac;
    
    // 插入模式串
    shared_ptr<ACNode> version1 = ac.insert("he", 1);
    shared_ptr<ACNode> version2 = ac.insert("she", 2);
    shared_ptr<ACNode> version3 = ac.insert("his", 3);
    
    // 构建失败指针
    ac.build_fail();
    
    // 匹配文本
    string text = "ushers";
    
    vector<int> results1 = ac.match(text, version1);
    cout << "Version 1 matches: ";
    for (int id : results1) {
        cout << id << " ";
    }
    cout << endl;
    
    vector<int> results2 = ac.match(text, version2);
    cout << "Version 2 matches: ";
    for (int id : results2) {
        cout << id << " ";
    }
    cout << endl;
    
    // 删除模式串
    shared_ptr<ACNode> version4 = ac.delete_pattern(2);
    ac.build_fail();
    
    vector<int> results4 = ac.match(text, version4);
    cout << "Version 4 matches: ";
    for (int id : results4) {
        cout << id << " ";
    }
    cout << endl;
    
    return 0;
}
```

### 输出结果

```
Version 1 matches: 1 
Version 2 matches: 2 1 
Version 4 matches: 1 
```

## 注意事项

1. **版本管理**：每次插入或删除操作都会创建一个新的版本，旧版本的状态会被保留
2. **失败指针构建**：每次修改自动机结构后，都需要重新调用build_fail()来构建失败指针
3. **线程安全**：AC自动机实例不是线程安全的，多线程环境下需要加锁
4. **内存管理**：使用shared_ptr自动管理内存，无需手动释放

## 常见问题

### Q: 为什么匹配结果为空？

A: 可能的原因：
1. 没有调用build_fail()构建失败指针
2. 文本中确实不包含任何模式串
3. 使用了错误的版本根节点

### Q: 为什么删除模式串后匹配结果没有变化？

A: 可能的原因：
1. 删除后没有重新调用build_fail()
2. 删除的模式串ID不存在
3. 使用了旧版本的根节点

### Q: 如何获取当前版本？

A: 使用get_current_version()函数获取当前版本号，使用get_current_root()函数获取当前版本的根节点。