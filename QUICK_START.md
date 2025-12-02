# 编译期JSON解析器 - 快速开始指南

## 🚀 快速开始

### 1. 项目结构

```
project/
├── MacroJson.h           # 推荐的宏实现（✅ 已验证）
├── JsonValidator.h       # 编译期验证器
├── README.md             # 项目说明
├── PROJECT_SUMMARY.md    # 项目总结
└── test_macro_json.cpp   # 测试文件（✅ 已验证）
```

### 2. 立即运行测试

```bash
# 编译测试程序
g++ -std=c++11 -Wall -Wextra -pedantic test_macro_json.cpp -o test_macro_json

# 运行测试程序
./test_macro_json
```

### 3. 预期输出

```
=== Macro JSON Parser Test ===
Name: server
Port: 8080
Debug: true

✓ All values parsed correctly!
```

## 💡 使用MacroJson.h

### 基本用法

```cpp
#include "MacroJson.h"

// 定义JSON数据
constexpr const char json_data[] = R"({
  "name": "server",
  "port": 8080,
  "debug": true
})";

int main() {
    // 解析字符串字段
    char name_buf[256];
    const char* server_name = JSON_GET_STR(json_data, "name", name_buf, sizeof(name_buf));
    
    // 解析整数字段
    int port = JSON_GET_INT(json_data, "port");
    
    // 解析布尔字段
    bool debug = JSON_GET_BOOL(json_data, "debug");
    
    // 使用解析后的值
    if (port == 8080 && debug) {
        // 执行相应操作
    }
    
    return 0;
}
```

### 宏接口详解

| 宏 | 功能 | 参数 | 返回值 |
|----|------|------|--------|
| `JSON_GET_STR` | 解析字符串字段 | `json`, `field_name`, `buf`, `max_len` | 解析后的字符串 |
| `JSON_GET_INT` | 解析整数字段 | `json`, `field_name` | 解析后的整数 |
| `JSON_GET_BOOL` | 解析布尔字段 | `json`, `field_name` | 解析后的布尔值 |

## ⚡ 快速开发示例

### 创建自己的测试文件

```cpp
// my_json_test.cpp
#include "MacroJson.h"
#include <iostream>
#include <cstring>

// 您的JSON数据
constexpr const char config_json[] = R"({
  "app_name": "my_app",
  "version": 1,
  "enabled": true,
  "timeout": 30,
  "database": "sqlite"
})";

int main() {
    std::cout << "=== My JSON Test ===" << std::endl;
    
    // 解析应用名称
    char app_name[100];
    const char* name = JSON_GET_STR(config_json, "app_name", app_name, sizeof(app_name));
    std::cout << "应用名称: " << name << std::endl;
    
    // 解析版本号
    int version = JSON_GET_INT(config_json, "version");
    std::cout << "版本号: " << version << std::endl;
    
    // 解析启用状态
    bool enabled = JSON_GET_BOOL(config_json, "enabled");
    std::cout << "启用状态: " << (enabled ? "启用" : "禁用") << std::endl;
    
    // 解析超时设置
    int timeout = JSON_GET_INT(config_json, "timeout");
    std::cout << "超时设置: " << timeout << "秒" << std::endl;
    
    // 解析数据库类型
    char database[50];
    const char* db_type = JSON_GET_STR(config_json, "database", database, sizeof(database));
    std::cout << "数据库类型: " << db_type << std::endl;
    
    // 验证所有字段
    bool all_valid = true;
    all_valid &= (std::strcmp(name, "my_app") == 0);
    all_valid &= (version == 1);
    all_valid &= (enabled == true);
    all_valid &= (timeout == 30);
    all_valid &= (std::strcmp(database, "sqlite") == 0);
    
    if (all_valid) {
        std::cout << "\n✓ 所有配置字段解析正确!" << std::endl;
    } else {
        std::cout << "\n✗ 配置解析错误!" << std::endl;
    }
    
    return 0;
}
```

### 编译和运行

```bash
# 编译
g++ -std=c++11 -Wall -Wextra -pedantic my_json_test.cpp -o my_json_test

# 运行
./my_json_test
```

### 预期输出

```
=== My JSON Test ===
应用名称: my_app
版本号: 1
启用状态: 启用
超时设置: 30秒
数据库类型: sqlite

✓ 所有配置字段解析正确!
```

## 🛠️ 编译器支持

### 支持的编译器
- ✅ g++ 5.4.0（C++11）
- ✅ g++ 6+（C++11/C++14）
- ✅ Clang 3.4+（C++11/C++14）
- ✅ MSVC 2015+（C++11/C++14）

### 编译选项推荐
```bash
# 基础编译
g++ -std=c++11 your_file.cpp -o your_program

# 带警告的编译（推荐）
g++ -std=c++11 -Wall -Wextra -pedantic your_file.cpp -o your_program

# 优化编译
g++ -std=c++11 -O2 your_file.cpp -o your_program
```

## 📚 进阶用法

### 结合运行期验证

```cpp
#include "MacroJson.h"

constexpr const char user_data[] = R"({
  "username": "admin",
  "password": "secret123",
  "is_active": true,
  "login_attempts": 5
})";

int main() {
    // 解析关键字段
    char username[50];
    JSON_GET_STR(user_data, "username", username, sizeof(username));
    
    char password[50];
    JSON_GET_STR(user_data, "password", password, sizeof(password));
    
    bool is_active = JSON_GET_BOOL(user_data, "is_active");
    int attempts = JSON_GET_INT(user_data, "login_attempts");
    
    // 进行运行期验证
    if (is_active && attempts < 10) {
        std::cout << "用户状态正常" << std::endl;
    } else {
        std::cout << "账户锁定或状态异常" << std::endl;
    }
    
    return 0;
}
```

## ❓ 常见问题

### 1. 编译错误
**问题**：`undefined reference to ...`
**解决方案**：确保包含了MacroJson.h头文件，并且链接了必要的库。

### 2. 运行时错误
**问题**：解析结果不正确
**解决方案**：检查JSON格式是否正确，字段名拼写是否正确。

### 3. 字符串缓冲区大小
**问题**：字符串被截断
**解决方案**：增大缓冲区大小，确保足够存储解析后的字符串。

## 🎯 性能提示

1. **缓冲区大小**：合理设置缓冲区大小，避免内存浪费
2. **错误检查**：在生产环境中添加适当的错误检查
3. **编译优化**：使用-O2编译选项提高运行时性能
4. **复用缓冲区**：在循环中复用缓冲区可以提高性能

## 🔗 参考资料

- [项目完整说明](README.md)
- [项目详细总结](PROJECT_SUMMARY.md)
- [C++11 constexpr文档](https://en.cppreference.com/w/cpp/language/constexpr)

---

## 🎉 开始您的编译期JSON解析之旅！

MacroJson.h提供了简单高效的JSON解析解决方案，特别适合：
- 配置文件解析
- 数据验证
- 应用程序启动时的配置加载
- 嵌入式系统中的JSON处理

立即开始使用，体验编译期JSON解析的强大功能！