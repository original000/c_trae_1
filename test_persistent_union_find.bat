@echo off

echo === 可持久化并查集测试 ===

:: 测试基本功能
echo.
echo 1. 测试基本功能:
persistent_union_find.exe < test_input1.txt

:: 测试食物链问题
echo.
echo 2. 测试食物链问题:
persistent_union_find.exe < test_input2.txt

echo.
echo === 测试完成 ===
pause