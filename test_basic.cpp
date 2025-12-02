#include <iostream>
#define PERSISTENT_UNION_FIND_TEST
#include "persistent_union_find.cpp"

// 将main函数重命名为test_main
int test_main() {
    std::cout << "=== 可持久化并查集基本功能测试 ===" << std::endl;
    
    // 创建一个包含5个元素的可持久化并查集
    PersistentUnionFind uf(5);
    
    std::cout << "初始版本: " << uf.get_current_version() << std::endl;
    std::cout << "版本数量: " << uf.get_num_versions() << std::endl;
    
    // 测试find功能
    std::cout << "find(0): " << uf.find(0) << std::endl;
    std::cout << "find(1): " << uf.find(1) << std::endl;
    
    // 执行合并操作
    uf = uf.union_sets(0, 1, 0); // 0和1是同类
    std::cout << "合并0和1后版本: " << uf.get_current_version() << std::endl;
    std::cout << "版本数量: " << uf.get_num_versions() << std::endl;
    
    // 检查是否在同一集合
    std::cout << "0和1是否在同一集合: " << uf.is_same(0, 1) << std::endl;
    std::cout << "0和2是否在同一集合: " << uf.is_same(0, 2) << std::endl;
    
    // 执行更多合并操作
    uf = uf.union_sets(1, 2, 1); // 1吃2
    std::cout << "合并1和2后版本: " << uf.get_current_version() << std::endl;
    
    uf = uf.union_sets(3, 4, 0); // 3和4是同类
    std::cout << "合并3和4后版本: " << uf.get_current_version() << std::endl;
    
    // 检查关系
    std::cout << "0和2的关系: " << (uf.get_relation(0) - uf.get_relation(2) + 3) % 3 << std::endl;
    
    // 测试撤销功能
    std::cout << "\n=== 撤销功能测试 ===" << std::endl;
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    if (uf.undo()) {
        std::cout << "撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 测试时间旅行功能
    std::cout << "\n=== 时间旅行功能测试 ===" << std::endl;
    int target_version = 1;
    if (uf.time_travel(target_version)) {
        std::cout << "时间旅行到版本" << target_version << "成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 测试保存和加载功能
    std::cout << "\n=== 保存和加载功能测试 ===" << std::endl;
    try {
        uf.save("test_state.bin");
        std::cout << "状态保存成功" << std::endl;
        
        PersistentUnionFind loaded_uf = PersistentUnionFind::load("test_state.bin");
        std::cout << "状态加载成功" << std::endl;
        std::cout << "加载后的版本数量: " << loaded_uf.get_num_versions() << std::endl;
        std::cout << "加载后的当前版本: " << loaded_uf.get_current_version() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "保存/加载失败: " << e.what() << std::endl;
    }
    
    std::cout << "\n=== 测试完成 ===" << std::endl;
    
    return 0;
}

// 主函数调用测试函数
int main() {
    return test_main();
}