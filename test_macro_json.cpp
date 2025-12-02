#include "MacroJson.h"
#include <iostream>
#include <cstdio>

constexpr const char test_json[] = R"({
  "name": "server",
  "port": 8080,
  "debug": true
})";

int main() {
    std::cout << "=== Macro JSON Parser Test ===" << std::endl;
    
    // 运行期解析 JSON
    const char* json = test_json;
    
    // 解析字符串字段
    char name_buf[256];
    const char* name = JSON_GET_STR(json, "name", name_buf, sizeof(name_buf));
    std::cout << "Name: " << name << std::endl;
    
    // 解析整数字段
    int port = JSON_GET_INT(json, "port");
    std::cout << "Port: " << port << std::endl;
    
    // 解析布尔字段
    bool debug = JSON_GET_BOOL(json, "debug");
    std::cout << "Debug: " << (debug ? "true" : "false") << std::endl;
    
    // 验证解析结果
    if (port == 8080 && std::strcmp(name, "server") == 0 && debug == true) {
        std::cout << "\n✓ All values parsed correctly!" << std::endl;
    } else {
        std::cout << "\n✗ Parsing error!" << std::endl;
    }
    
    return 0;
}