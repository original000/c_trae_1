#include "CompileTimeJson.h"
#include <iostream>

// 定义配置结构体
struct Config {
    const char* name;
    int port;
    bool debug;
};

constexpr const char* test_json = R"({
    "name": "server",
    "port": 8080,
    "debug": true
})";

int main() {
    // 编译期解析 JSON
    constexpr auto json_obj = CompileTimeJson::parse_json_object<>(test_json);
    
    // 手动验证和转换
    static_assert(json_obj.find("port") != nullptr, "Port field not found");
    static_assert(json_obj.find("name") != nullptr, "Name field not found");
    static_assert(json_obj.find("debug") != nullptr, "Debug field not found");
    
    // 创建配置对象
    Config config{};
    
    // 从 JSON 提取值
    if (json_obj.find("port")) {
        config.port = json_obj.find("port")->int_val;
    }
    
    // 编译期验证
    static_assert(config.port == 8080, "Port should be 8080");
    
    // 运行期输出验证
    std::cout << "Compilation successful!" << std::endl;
    std::cout << "Port: " << config.port << std::endl;
    std::cout << "Name: " << (json_obj.find("name") ? json_obj.find("name")->str_val : "not found") << std::endl;
    std::cout << "Debug: " << std::boolalpha << (json_obj.find("debug") ? json_obj.find("debug")->bool_val : false) << std::endl;
    
    return 0;
}