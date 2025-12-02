# 编译说明

## 前提条件

要编译这个项目，您需要安装以下软件：

1. C++14编译器（如g++ 5.0+或Visual Studio 2015+）
2. Make工具（可选，用于简化编译过程）

## 安装C++编译器

### 选项1：安装MinGW（推荐）

1. 访问MinGW官网：https://sourceforge.net/projects/mingw-w64/
2. 下载最新版本的MinGW-w64安装程序
3. 运行安装程序，选择以下选项：
   - Architecture: x86_64
   - Threads: posix
   - Exception: seh
   - Build revision: 0
4. 将MinGW的bin目录添加到系统PATH环境变量中

### 选项2：安装Visual Studio

1. 访问Visual Studio官网：https://visualstudio.microsoft.com/
2. 下载并安装Visual Studio Community版
3. 在安装过程中选择"C++开发工具"

## 编译项目

### 使用Makefile编译

```bash
make
```

### 手动编译

```bash
g++ -std=c++14 -Wall -Wextra -O2 main.cpp lz77.cpp lz78.cpp lzw.cpp -o compressor
```

### 使用Visual Studio编译

1. 打开Visual Studio
2. 创建一个新的空项目
3. 将所有.cpp和.h文件添加到项目中
4. 选择"Release"配置
5. 点击"生成"菜单中的"生成解决方案"

## 运行程序

```bash
./compressor
```

## 常见问题

### 问题1：找不到g++编译器

**解决方案：**
1. 确保MinGW已正确安装
2. 检查系统PATH环境变量是否包含MinGW的bin目录
3. 重新启动命令提示符

### 问题2：编译错误

**解决方案：**
1. 确保使用的是C++14兼容的编译器
2. 检查代码中是否有语法错误
3. 确保所有依赖文件都存在

### 问题3：运行时错误

**解决方案：**
1. 确保输入数据格式正确
2. 检查内存使用情况
3. 添加调试信息以定位问题