#!/bin/bash

# 测试可持久化并查集程序

echo "=== 可持久化并查集测试 ==="

# 测试基本功能
echo -e "\n1. 测试基本功能:"
./persistent_union_find << EOF
2
EOF

# 测试食物链问题
echo -e "\n2. 测试食物链问题:"
./persistent_union_find << EOF
1
10 5
1 1 2
2 2 3
1 1 3
2 3 1
1 5 5
EOF

echo -e "\n=== 测试完成 ==="