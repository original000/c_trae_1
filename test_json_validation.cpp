#include "JsonValidator.h"
#include <iostream>

constexpr const char* test_json = R"({
    "name": "server",
    "port": 8080,
    "debug": true
})";

// 编译期验证 JSON 结构
static_assert(JsonValidator::has_field(test_json, "name"), "JSON missing required field: name");
static_assert(JsonValidator::has_field(test_json, "port"), "JSON missing required field: port");
static_assert(JsonValidator::has_field(test_json, "debug"), "JSON missing required field: debug");

int main() {
    // 运行期解析 JSON 字段
    int port = JsonValidator::get_int(test_json, "port");
    bool debug = JsonValidator::get_bool(test_json, "debug");
    char name_buf[20] = {};
    const char* name = JsonValidator::get_str(test_json, "name", name_buf, sizeof(name_buf));
    
    // 输出验证结果
    std::cout << "=== JSON Parsing Test ===" << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Port: " << port << std::endl;
    std::cout << "Debug: " << std::boolalpha << debug << std::endl;
    
    // 验证值是否符合预期
    if (port == 8080 && JsonValidator::str_eq(name, "server") && debug == true) {
        std::cout << "\n✓ JSON parsing successful!" << std::endl;
        std::cout << "✓ All required fields are present and valid." << std::endl;
    } else {
        std::cout << "\n✗ JSON parsing failed!" << std::endl;
        std::cout << "✗ Some fields have incorrect values." << std::endl;
        return 1;
    }
    
    return 0;
}