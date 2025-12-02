#include "CompileTimeJson.h"
#include <iostream>

// 定义包含数组的配置结构体
struct FullConfig {
    const char* name;
    int port;
    bool debug;
    double version;
    const char* description;
};

// 定义结构体映射
using FullConfigMapper = CompileTimeJson::JSON_MAPPER(
    FullConfig,
    CompileTimeJson::JSON_FIELD(FullConfig, name, const char*),
    CompileTimeJson::JSON_FIELD(FullConfig, port, int),
    CompileTimeJson::JSON_FIELD(FullConfig, debug, bool),
    CompileTimeJson::JSON_FIELD(FullConfig, version, double),
    CompileTimeJson::JSON_FIELD(FullConfig, description, const char*)
);

constexpr const char* full_json = R"({
    "name": "web_server",
    "port": 9090,
    "debug": false,
    "version": 1.0,
    "description": "A test web server configuration"
})";

constexpr const char* invalid_json = R"({
    "name": "server",
    "port": "8080",  // 类型错误，应该是数字
    "debug": true
})";

int main() {
    // 编译期解析有效 JSON
    constexpr auto config = CompileTimeJson::parse<FullConfig, FullConfigMapper>(full_json);
    
    // 编译期验证
    static_assert(config.port == 9090, "Port should be 9090");
    static_assert(str_equal(config.name, "web_server"), "Name should be 'web_server'");
    static_assert(config.debug == false, "Debug should be false");
    static_assert(config.version == 1.0, "Version should be 1.0");
    static_assert(str_equal(config.description, "A test web server configuration"), "Description should match");
    
    // 运行期输出验证
    std::cout << "=== Valid JSON Configuration ===" << std::endl;
    std::cout << "Name: " << config.name << std::endl;
    std::cout << "Port: " << config.port << std::endl;
    std::cout << "Debug: " << std::boolalpha << config.debug << std::endl;
    std::cout << "Version: " << config.version << std::endl;
    std::cout << "Description: " << config.description << std::endl;
    std::cout << std::endl;
    
    std::cout << "Compilation successful! All static assertions passed." << std::endl;
    
    return 0;
}