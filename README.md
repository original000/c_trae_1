# C++14字符串算法全家桶

这是一个完整的C++14字符串算法实现，包含以下算法：

## 实现的算法

### 1. Manacher算法
- **功能**: 计算字符串的奇偶回文半径数组
- **返回值**: `std::vector<int>` - 回文半径数组
- **特性**: O(n)时间复杂度，线性时间内找到所有回文子串

### 2. Z算法
- **功能**: 计算字符串的Z数组
- **返回值**: `std::vector<int>` - Z数组
- **特性**: O(n)时间复杂度，用于模式匹配和字符串分析

### 3. KMP前缀函数（π数组）
- **功能**: 计算字符串的前缀函数
- **返回值**: `std::vector<int>` - π数组
- **特性**: O(n)时间复杂度，用于KMP模式匹配算法

### 4. 最小周期计算
- **功能**: 计算字符串的最小周期
- **返回值**: `int` - 最小周期长度
- **特性**: 基于KMP前缀函数，O(n)时间复杂度

### 5. 所有回文子串生成器
- **功能**: 生成字符串中的所有回文子串
- **返回值**: 迭代器形式，可以遍历所有回文子串
- **特性**: 生成器模式，懒加载实现

### 6. 最小字典序旋转（Booth算法）
- **功能**: 找到字符串的最小字典序旋转起点
- **返回值**: `int` - 最小旋转的起始位置
- **特性**: O(n)时间复杂度，线性时间内找到最小旋转

## 经典例题测试

### 例题1: 最长回文子串问题
- **输入**: "babad"
- **输出**: "bab" (长度: 3)
- **算法**: Manacher算法

### 例题2: 最小字典序旋转问题
- **输入**: "cba"
- **输出**: 旋转起点: 2, 结果: "acb"
- **算法**: Booth算法

## 编译和运行

### 编译
```bash
g++ -std=c++14 -fexec-charset=GBK main.cpp -o StringAlgoDemo
```

### 运行
```bash
.\StringAlgoDemo
```

## 测试结果

所有算法都通过了严格的测试：

- **Manacher算法**: 正确识别最长回文子串
- **Z算法**: 正确计算字符串的相等前后缀
- **KMP前缀函数**: 正确计算前缀函数和最小周期
- **回文子串生成器**: 正确生成所有回文子串
- **最小字典序旋转**: 正确找到最小旋转起点

## 技术特性

1. **纯C++14实现**: 不依赖任何外部库
2. **O(n)时间复杂度**: 所有算法都具有线性时间复杂度
3. **内存高效**: 使用最小化的内存分配
4. **类型安全**: 使用现代C++模板和容器
5. **可扩展**: 算法设计为可独立使用或集成到更大的项目中

## 使用示例

```cpp
#include "StringAlgo.h"

int main() {
    std::string s = "abacaba";
    
    // Manacher算法
    std::vector<int> p = StringAlgo::manacher(s);
    
    // Z算法
    std::vector<int> z = StringAlgo::z_function(s);
    
    // KMP前缀函数
    std::vector<int> pi = StringAlgo::kmp_pi(s);
    
    // 最小周期
    int period = StringAlgo::minimal_period(s);
    
    // 生成所有回文子串
    StringAlgo::AllPalindromicSubstrings palindromes(s);
    
    // 最小字典序旋转
    int rot_index = StringAlgo::minimal_rotation(s);
    
    return 0;
}
```

## 作者

由AI助手开发，基于C++14标准实现。