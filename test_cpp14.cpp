#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <unordered_map>

// 测试C++14特性
template<typename T>
auto get_value(const T& container, const std::string& key) {
    if (container.find(key) != container.end()) {
        return container.at(key);
    }
    return 0;
}

int main() {
    std::cout << "Testing C++14 features..." << std::endl;
    
    // 测试auto返回类型
    std::unordered_map<std::string, int> map;
    map["a"] = 1;
    map["b"] = 2;
    std::cout << "Value of 'a': " << get_value(map, "a") << std::endl;
    std::cout << "Value of 'c': " << get_value(map, "c") << std::endl;
    
    // 测试Lambda函数
    auto add = [](int a, int b) { return a + b; };
    std::cout << "3 + 5 = " << add(3, 5) << std::endl;
    
    // 测试智能指针
    std::shared_ptr<int> ptr = std::make_shared<int>(42);
    std::cout << "Smart pointer value: " << *ptr << std::endl;
    
    // 测试范围for循环
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::cout << "Vector elements: ";
    for (auto& num : vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    std::cout << "C++14 features are working correctly!" << std::endl;
    return 0;
}