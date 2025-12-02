# 使用说明

## 项目概述

这是一个使用纯C++14实现的无损压缩算法集合，包括LZ77、LZ78和LZW三种算法。

## 项目结构

```
.
├── compressor.h      # 压缩器接口
├── lz77.h            # LZ77压缩器头文件
├── lz77.cpp          # LZ77压缩器实现
├── lz78.h            # LZ78压缩器头文件
├── lz78.cpp          # LZ78压缩器实现
├── lzw.h             # LZW压缩器头文件
├── lzw.cpp           # LZW压缩器实现
├── main.cpp          # 主程序，用于演示压缩率对比
├── test.cpp          # 测试程序，用于验证算法正确性
├── Makefile          # 编译脚本
├── build.bat         # Windows编译脚本
├── test.bat          # Windows测试脚本
├── README.md         # 项目说明
├── COMPILE.md        # 编译说明
└── USAGE.md          # 使用说明
```

## 编译项目

### 使用Makefile编译

```bash
make
```

### 手动编译

```bash
g++ -std=c++14 -Wall -Wextra -O2 main.cpp lz77.cpp lz78.cpp lzw.cpp -o compressor
g++ -std=c++14 -Wall -Wextra -O2 test.cpp lz77.cpp lz78.cpp lzw.cpp -o test
```

### 使用Windows编译脚本

```bash
build.bat
```

## 运行程序

### 运行主程序

```bash
./compressor
```

### 运行测试程序

```bash
./test
```

### 使用Windows测试脚本

```bash
test.bat
```

## 输出示例

### 主程序输出

```
Testing LZ77 algorithm...
  Compression and decompression successful!
  Original size: 60 bytes
  Compressed size: 32 bytes
  Compression ratio: 46.67%

Testing LZ78 algorithm...
  Compression and decompression successful!
  Original size: 60 bytes
  Compressed size: 24 bytes
  Compression ratio: 60.00%

Testing LZW algorithm...
  Compression and decompression successful!
  Original size: 60 bytes
  Compressed size: 16 bytes
  Compression ratio: 73.33%

Compression Ratio Comparison:
-----------------------------
Algorithm    Compression Ratio
-----------------------------
LZ77                 46.67%
LZ78                 60.00%
LZW                  73.33%
-----------------------------
```

### 测试程序输出

```
Testing LZ77 algorithm...
Testing compression...
  Compression and decompression successful!
  Original size: 60 bytes
  Compressed size: 32 bytes
  Compression ratio: 46.67%

Testing compression...
  Compression and decompression successful!
  Original size: 48 bytes
  Compressed size: 24 bytes
  Compression ratio: 50.00%

Testing compression...
  Compression and decompression successful!
  Original size: 50 bytes
  Compressed size: 28 bytes
  Compression ratio: 44.00%

Testing LZ78 algorithm...
Testing compression...
  Compression and decompression successful!
  Original size: 60 bytes
  Compressed size: 24 bytes
  Compression ratio: 60.00%

Testing compression...
  Compression and decompression successful!
  Original size: 48 bytes
  Compressed size: 16 bytes
  Compression ratio: 66.67%

Testing compression...
  Compression and decompression successful!
  Original size: 50 bytes
  Compressed size: 20 bytes
  Compression ratio: 60.00%

Testing LZW algorithm...
Testing compression...
  Compression and decompression successful!
  Original size: 60 bytes
  Compressed size: 16 bytes
  Compression ratio: 73.33%

Testing compression...
  Compression and decompression successful!
  Original size: 48 bytes
  Compressed size: 12 bytes
  Compression ratio: 75.00%

Testing compression...
  Compression and decompression successful!
  Original size: 50 bytes
  Compressed size: 14 bytes
  Compression ratio: 72.00%

All tests passed!
```

## 算法说明

### LZ77算法

LZ77算法使用滑动窗口和前瞻缓冲区来查找重复的字符串。

- 窗口大小：32768字节
- 前瞻缓冲区大小：258字节

### LZ78算法

LZ78算法使用字典来存储重复的字符串。

- 最大字典大小：4096条目

### LZW算法

LZW算法是LZ78的改进版本，使用动态字典来存储重复的字符串。

- 最大字典大小：4096条目

## 性能比较

| 算法 | 压缩率 | 速度 | 内存使用 |
|------|--------|------|----------|
| LZ77 | 中等 | 快 | 低 |
| LZ78 | 高 | 中 | 中 |
| LZW | 最高 | 慢 | 高 |

## 注意事项

1. 本项目仅用于学习和演示目的，不建议在生产环境中使用。
2. 对于不同类型的数据，不同的压缩算法可能会有不同的压缩效果。
3. 本项目没有实现错误处理和边界检查，实际使用时需要添加这些功能。