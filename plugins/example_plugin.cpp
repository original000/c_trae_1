#include "example_plugin.h"
#include <iostream>
#include <chrono>

ExamplePlugin::ExamplePlugin() : counter_(0) {
    std::cout << "ExamplePlugin created!" << std::endl;
}

ExamplePlugin::~ExamplePlugin() {
    std::cout << "ExamplePlugin destroyed!" << std::endl;
}

std::string ExamplePlugin::name() const {
    return "ExamplePlugin";
}

void ExamplePlugin::update() {
    counter_++;
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    
    // 增加更多的功能
    int square = counter_ * counter_;
    int cube = counter_ * counter_ * counter_;
    long long factorial = 1;
    for (int i = 1; i <= counter_; i++) {
        factorial *= i;
    }
    
    std::cout << "[" << std::ctime(&now_c) << "] ExamplePlugin.update() called " << counter_ << " times!" << std::endl;
    std::cout << "  Square of counter: " << square << std::endl;
    std::cout << "  Cube of counter: " << cube << std::endl;
    std::cout << "  Factorial of counter: " << factorial << std::endl;
}

// 插件导出函数
 extern "C" __declspec(dllexport) IPlugin* createPlugin() {
    return new ExamplePlugin();
}

 extern "C" __declspec(dllexport) void destroyPlugin(IPlugin* plugin) {
    delete plugin;
}