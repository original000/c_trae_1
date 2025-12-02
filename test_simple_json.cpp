#include "ConstJsonParser.h"
#include <iostream>

constexpr const char* test_json = R"({
    "name": "server",
    "port": 8080,
    "debug": true
})";

// 编译期解析 JSON
constexpr auto json_obj = ConstJson::parse_obj<>(test_json);

int main() {
    // 编译期验证字段存在
    static_assert(json_obj.find("port") != nullptr, "Port field not found");
    static_assert(json_obj.find("name") != nullptr, "Name field not found");
    static_assert(json_obj.find("debug") != nullptr, "Debug field not found");
    
    // 编译期验证类型
    static_assert(json_obj.find("port")->type == ConstJson::JsonField<>::INT, "Port wrong type");
    static_assert(json_obj.find("name")->type == ConstJson::JsonField<>::STRING, "Name wrong type");
    static_assert(json_obj.find("debug")->type == ConstJson::JsonField<>::BOOL, "Debug wrong type");
    
    // 运行期输出验证
    std::cout << "=== Compile-time JSON Parsing Test ===" << std::endl;
    std::cout << "Port: " << json_obj.find("port")->int_val << std::endl;
    std::cout << "Name: " << json_obj.find("name")->str_val << std::endl;
    std::cout << "Debug: " << std::boolalpha << json_obj.find("debug")->bool_val << std::endl;
    
    std::cout << "\n✓ JSON parsing works!" << std::endl;
    
    return 0;
}