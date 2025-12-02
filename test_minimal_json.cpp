#include "SimpleJson.h"
#include <iostream>

constexpr const char* test_json = R"({
    "name": "server",
    "port": 8080,
    "debug": true
})";

int main() {
    // 编译期验证字段存在
    static_assert(SimpleJson::find_field(test_json, "port") != nullptr, "Port field not found");
    static_assert(SimpleJson::find_field(test_json, "name") != nullptr, "Name field not found");
    static_assert(SimpleJson::find_field(test_json, "debug") != nullptr, "Debug field not found");
    
    // 运行期解析和输出
    int port = SimpleJson::get_int(test_json, "port");
    bool debug = SimpleJson::get_bool(test_json, "debug");
    char name_buf[20] = {};
    const char* name = SimpleJson::get_str(test_json, "name", name_buf);
    
    std::cout << "=== JSON Parsing Test ===" << std::endl;
    std::cout << "Port: " << port << std::endl;
    std::cout << "Debug: " << std::boolalpha << debug << std::endl;
    std::cout << "Name: " << name << std::endl;
    
    std::cout << "\n✓ JSON parsing works!" << std::endl;
    
    return 0;
}