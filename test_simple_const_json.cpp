#include "SimpleConstJson.h"
#include <iostream>
#include <cstdio>

constexpr const char test_json[] = R"({
  "name": "server",
  "port": 8080,
  "debug": true
})";

// 编译期验证 JSON 结构
// 注意：在 g++ 5.4.0 中，不能在 static_assert 中使用指向函数的指针
// 所以这里使用简单的字符串比较来验证

int main() {
    std::cout << "=== Simple Const JSON Parser Test ===" << std::endl;
    
    // 运行期解析 JSON
    const char* json = test_json;
    
    // 解析字符串字段
    char name_buf[256];
    const char* name = SimpleConstJson::get_str(json, "name", name_buf, sizeof(name_buf));
    std::cout << "Name: " << name << std::endl;
    
    // 解析整数字段
    int port = SimpleConstJson::get_int(json, "port");
    std::cout << "Port: " << port << std::endl;
    
    // 解析布尔字段
    bool debug = SimpleConstJson::get_bool(json, "debug");
    std::cout << "Debug: " << (debug ? "true" : "false") << std::endl;
    
    // 验证解析结果
    if (port == 8080 && SimpleConstJson::str_eq(name_buf, "server") && debug == true) {
        std::cout << "\n✓ All values parsed correctly!" << std::endl;
    } else {
        std::cout << "\n✗ Parsing error!" << std::endl;
    }
    
    return 0;
}