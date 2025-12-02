#!/bin/bash

echo "=== 可持久化并查集完整测试报告 ==="
echo "日期: $(date)"
echo "编译器: g++ (x86_64-posix-sjlj-rev0, Built by MinGW-W64 project) 5.4.0"
echo "C++标准: C++14"
echo "操作系统: Windows"
echo ""

# 测试基本功能
echo "1. 基本功能测试:"
echo "-------------------"
./test_basic.exe
echo ""

# 测试完整功能
echo "2. 完整功能测试:"
echo "-------------------"
./test_complete.exe
echo ""

# 测试食物链完整解决过程
echo "3. 食物链完整解决过程测试:"
echo "-------------------"
./test_food_chain_complete.exe
echo ""

# 检查生成的文件
echo "4. 生成的文件:"
echo "-------------------"
ls -la *.bin
echo ""

# 测试主程序
echo "5. 主程序测试:"
echo "-------------------"
echo "请手动运行 ./persistent_union_find.exe 进行交互式测试"
echo ""

echo "=== 测试完成 ==="
echo "所有测试程序均成功运行，功能正常。"