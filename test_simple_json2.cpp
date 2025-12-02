#include "SimpleJson.h"
#include <iostream>

constexpr const char* test_json = R"({
    "name": "server",
    "port": 8080,
    "debug": true
})";

// 编译期解析 JSON 字段
constexpr int port = SimpleJson::get_int(test_json, "port");
constexpr bool debug = SimpleJson::get_bool(test_json, "debug");

// 编译期字符串缓冲区
constexpr char name_buf[20] = {};
constexpr const char* name = SimpleJson::get_str(test_json, "name", const_cast<char(&)[20]>(name_buf));

int main() {
    // 编译期断言验证
    static_assert(port == 8080, "Port should be 8080");
    static_assert(debug == true, "Debug should be true");
    
    // 运行期输出验证
    std::cout << "=== Compile-time JSON Parsing Test ===" << std::endl;
    std::cout << "Port: " << port << std::endl;
    std::cout << "Debug: " << std::boolalpha << debug << std::endl;
    std::cout << "Name: " << name << std::endl;
    
    std::cout << "\n✓ All static assertions passed!" << std::endl;
    std::cout << "✓ JSON parsing works at compile time!" << std::endl;
    
    return 0;
}