#include <iostream>
#define PERSISTENT_UNION_FIND_TEST
#include "persistent_union_find.cpp"

// 测试食物链问题的完整解决过程，包括撤销和版本回溯
int test_food_chain_with_undo() {
    std::cout << "=== 食物链问题完整解决过程测试 ===" << std::endl;
    
    // 创建一个包含10个动物的可持久化并查集
    PersistentUnionFind uf(10);
    
    std::cout << "初始版本: " << uf.get_current_version() << std::endl;
    
    // 执行一系列食物链操作
    std::cout << "\n执行食物链操作: " << std::endl;
    
    // 操作1: 1和2是同类
    uf = uf.union_sets(1, 2, 0);
    std::cout << "操作1: 1和2是同类，版本: " << uf.get_current_version() << std::endl;
    
    // 操作2: 2吃3
    uf = uf.union_sets(2, 3, 1);
    std::cout << "操作2: 2吃3，版本: " << uf.get_current_version() << std::endl;
    
    // 操作3: 3吃4
    uf = uf.union_sets(3, 4, 1);
    std::cout << "操作3: 3吃4，版本: " << uf.get_current_version() << std::endl;
    
    // 操作4: 4和5是同类
    uf = uf.union_sets(4, 5, 0);
    std::cout << "操作4: 4和5是同类，版本: " << uf.get_current_version() << std::endl;
    
    // 操作5: 5吃6
    uf = uf.union_sets(5, 6, 1);
    std::cout << "操作5: 5吃6，版本: " << uf.get_current_version() << std::endl;
    
    // 检查当前状态
    std::cout << "\n当前状态检查: " << std::endl;
    std::cout << "1和3的关系: " << (uf.get_relation(1) - uf.get_relation(3) + 3) % 3 << std::endl;
    std::cout << "1和4的关系: " << (uf.get_relation(1) - uf.get_relation(4) + 3) % 3 << std::endl;
    std::cout << "1和5的关系: " << (uf.get_relation(1) - uf.get_relation(5) + 3) % 3 << std::endl;
    std::cout << "1和6的关系: " << (uf.get_relation(1) - uf.get_relation(6) + 3) % 3 << std::endl;
    
    // 测试撤销功能
    std::cout << "\n=== 撤销功能测试 ===" << std::endl;
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    // 撤销一次操作
    if (uf.undo()) {
        std::cout << "撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 检查撤销后的状态
    std::cout << "\n撤销后的状态检查: " << std::endl;
    std::cout << "1和5的关系: " << (uf.get_relation(1) - uf.get_relation(5) + 3) % 3 << std::endl;
    std::cout << "1和6的关系: " << (uf.get_relation(1) - uf.get_relation(6) + 3) % 3 << std::endl;
    
    // 再撤销一次操作
    if (uf.undo()) {
        std::cout << "再次撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 检查再次撤销后的状态
    std::cout << "\n再次撤销后的状态检查: " << std::endl;
    std::cout << "1和4的关系: " << (uf.get_relation(1) - uf.get_relation(4) + 3) % 3 << std::endl;
    std::cout << "1和5的关系: " << (uf.get_relation(1) - uf.get_relation(5) + 3) % 3 << std::endl;
    
    // 测试时间旅行功能
    std::cout << "\n=== 时间旅行功能测试 ===" << std::endl;
    
    // 时间旅行到版本2
    int target_version = 2;
    if (uf.time_travel(target_version)) {
        std::cout << "时间旅行到版本" << target_version << "成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 检查时间旅行后的状态
    std::cout << "\n时间旅行到版本2后的状态检查: " << std::endl;
    std::cout << "1和3的关系: " << (uf.get_relation(1) - uf.get_relation(3) + 3) % 3 << std::endl;
    std::cout << "1和4的关系: " << (uf.get_relation(1) - uf.get_relation(4) + 3) % 3 << std::endl;
    
    // 时间旅行到版本4
    target_version = 4;
    if (uf.time_travel(target_version)) {
        std::cout << "时间旅行到版本" << target_version << "成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 检查时间旅行后的状态
    std::cout << "\n时间旅行到版本4后的状态检查: " << std::endl;
    std::cout << "1和5的关系: " << (uf.get_relation(1) - uf.get_relation(5) + 3) % 3 << std::endl;
    std::cout << "1和6的关系: " << (uf.get_relation(1) - uf.get_relation(6) + 3) % 3 << std::endl;
    
    // 测试多版本保存和加载
    std::cout << "\n=== 多版本保存和加载测试 ===" << std::endl;
    try {
        uf.save("food_chain_complete_states.bin");
        std::cout << "多版本状态保存成功" << std::endl;
        
        PersistentUnionFind loaded_uf = PersistentUnionFind::load("food_chain_complete_states.bin");
        std::cout << "多版本状态加载成功" << std::endl;
        std::cout << "加载后的版本数量: " << loaded_uf.get_num_versions() << std::endl;
        
        // 测试加载后的撤销功能
        std::cout << "\n加载后的撤销功能测试: " << std::endl;
        std::cout << "加载后的当前版本: " << loaded_uf.get_current_version() << std::endl;
        
        if (loaded_uf.undo()) {
            std::cout << "加载后的撤销操作成功，当前版本: " << loaded_uf.get_current_version() << std::endl;
        }
        
        // 测试加载后的时间旅行功能
        target_version = 2;
        if (loaded_uf.time_travel(target_version)) {
            std::cout << "加载后的时间旅行到版本" << target_version << "成功" << std::endl;
            std::cout << "加载后的当前版本: " << loaded_uf.get_current_version() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cout << "多版本保存/加载失败: " << e.what() << std::endl;
    }
    
    std::cout << "\n=== 食物链问题完整解决过程测试完成 ===" << std::endl;
    return 0;
}

// 主函数
int main() {
    return test_food_chain_with_undo();
}