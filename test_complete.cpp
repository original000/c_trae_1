#include <iostream>
#define PERSISTENT_UNION_FIND_TEST
#include "persistent_union_find.cpp"

// 测试可持久化并查集的所有功能
int test_persistent_union_find() {
    std::cout << "=== 可持久化并查集完整功能测试 ===" << std::endl;
    
    // 1. 基本功能测试
    std::cout << "\n1. 基本功能测试:" << std::endl;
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
    
    // 2. 关系测试
    std::cout << "\n2. 关系测试:" << std::endl;
    uf = uf.union_sets(1, 2, 1); // 1吃2
    std::cout << "合并1和2后版本: " << uf.get_current_version() << std::endl;
    
    // 检查关系
    int rel_0_2 = (uf.get_relation(0) - uf.get_relation(2) + 3) % 3;
    std::cout << "0和2的关系: " << rel_0_2 << std::endl;
    std::cout << "0和2的关系是否正确(应为1): " << (rel_0_2 == 1) << std::endl;
    
    // 3. 撤销功能测试
    std::cout << "\n3. 撤销功能测试:" << std::endl;
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    if (uf.undo()) {
        std::cout << "撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 4. 时间旅行功能测试
    std::cout << "\n4. 时间旅行功能测试:" << std::endl;
    int target_version = 1;
    if (uf.time_travel(target_version)) {
        std::cout << "时间旅行到版本" << target_version << "成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 5. 保存和加载功能测试
    std::cout << "\n5. 保存和加载功能测试:" << std::endl;
    try {
        uf.save("test_state.bin");
        std::cout << "状态保存成功" << std::endl;
        
        PersistentUnionFind loaded_uf = PersistentUnionFind::load("test_state.bin");
        std::cout << "状态加载成功" << std::endl;
        std::cout << "加载后的版本数量: " << loaded_uf.get_num_versions() << std::endl;
        std::cout << "加载后的当前版本: " << loaded_uf.get_current_version() << std::endl;
        
        // 验证加载后的功能
        std::cout << "加载后的find(0): " << loaded_uf.find(0) << std::endl;
        std::cout << "加载后的find(1): " << loaded_uf.find(1) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "保存/加载失败: " << e.what() << std::endl;
    }
    
    // 6. 食物链问题测试
    std::cout << "\n6. 食物链问题测试:" << std::endl;
    PersistentUnionFind food_chain_uf(10); // 10个动物
    
    // 执行一系列食物链操作
    food_chain_uf = food_chain_uf.union_sets(1, 2, 0); // 1和2是同类
    food_chain_uf = food_chain_uf.union_sets(2, 3, 1); // 2吃3
    food_chain_uf = food_chain_uf.union_sets(3, 4, 1); // 3吃4
    
    // 检查关系
    int rel_1_3 = (food_chain_uf.get_relation(1) - food_chain_uf.get_relation(3) + 3) % 3;
    std::cout << "1和3的关系: " << rel_1_3 << std::endl;
    std::cout << "1和3的关系是否正确(应为1): " << (rel_1_3 == 1) << std::endl;
    
    int rel_1_4 = (food_chain_uf.get_relation(1) - food_chain_uf.get_relation(4) + 3) % 3;
    std::cout << "1和4的关系: " << rel_1_4 << std::endl;
    std::cout << "1和4的关系是否正确(应为2): " << (rel_1_4 == 2) << std::endl;
    
    // 7. 版本回溯测试
    std::cout << "\n7. 版本回溯测试:" << std::endl;
    std::cout << "当前版本: " << food_chain_uf.get_current_version() << std::endl;
    
    // 撤销两次操作
    food_chain_uf.undo();
    food_chain_uf.undo();
    std::cout << "撤销两次后版本: " << food_chain_uf.get_current_version() << std::endl;
    
    // 时间旅行到特定版本
    food_chain_uf.time_travel(2);
    std::cout << "时间旅行到版本2后: " << food_chain_uf.get_current_version() << std::endl;
    
    // 8. 多版本保存和加载测试
    std::cout << "\n8. 多版本保存和加载测试:" << std::endl;
    try {
        food_chain_uf.save("food_chain_states.bin");
        std::cout << "多版本状态保存成功" << std::endl;
        
        PersistentUnionFind loaded_food_chain = PersistentUnionFind::load("food_chain_states.bin");
        std::cout << "多版本状态加载成功" << std::endl;
        std::cout << "加载后的版本数量: " << loaded_food_chain.get_num_versions() << std::endl;
        
        // 测试不同版本的功能
        for (int i = 0; i < loaded_food_chain.get_num_versions(); ++i) {
            loaded_food_chain.time_travel(i);
            std::cout << "版本" << i << ": find(1) = " << loaded_food_chain.find(1) << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "多版本保存/加载失败: " << e.what() << std::endl;
    }
    
    std::cout << "\n=== 所有测试完成 ===" << std::endl;
    return 0;
}

// 主函数
int main() {
    return test_persistent_union_find();
}