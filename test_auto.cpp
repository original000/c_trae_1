#include <iostream>
#include "persistent_union_find.cpp"

#define PERSISTENT_UNION_FIND_TEST

void test_basic_functionality() {
    std::cout << "=== 基本功能测试 ===" << std::endl;
    
    PersistentUnionFind uf(5);
    
    std::cout << "初始版本: " << uf.get_current_version() << std::endl;
    std::cout << "版本数量: " << uf.get_num_versions() << std::endl;
    
    // 测试find功能
    std::cout << "find(0): " << uf.find(0) << std::endl;
    std::cout << "find(1): " << uf.find(1) << std::endl;
    
    // 测试union功能
    uf = uf.union_sets(0, 1, 0); // 0和1是同类
    std::cout << "合并0和1后版本: " << uf.get_current_version() << std::endl;
    std::cout << "版本数量: " << uf.get_num_versions() << std::endl;
    
    // 测试is_same功能
    std::cout << "0和1是否在同一集合: " << uf.is_same(0, 1) << std::endl;
    std::cout << "0和2是否在同一集合: " << uf.is_same(0, 2) << std::endl;
    
    // 执行更多操作
    uf = uf.union_sets(1, 2, 1); // 1吃2
    std::cout << "合并1和2后版本: " << uf.get_current_version() << std::endl;
    
    uf = uf.union_sets(3, 4, 0); // 3和4是同类
    std::cout << "合并3和4后版本: " << uf.get_current_version() << std::endl;
    
    // 测试关系
    std::cout << "0和2的关系: " << (uf.get_relation(0) - uf.get_relation(2) + 3) % 3 << std::endl;
    
    std::cout << "=== 基本功能测试完成 ===" << std::endl << std::endl;
}

void test_undo_functionality() {
    std::cout << "=== 撤销功能测试 ===" << std::endl;
    
    PersistentUnionFind uf(5);
    
    // 执行一些操作
    uf = uf.union_sets(0, 1, 0);
    uf = uf.union_sets(1, 2, 1);
    uf = uf.union_sets(3, 4, 0);
    
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    // 测试撤销
    if (uf.undo()) {
        std::cout << "撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    } else {
        std::cout << "撤销操作失败" << std::endl;
    }
    
    // 测试多次撤销
    if (uf.undo()) {
        std::cout << "再次撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    } else {
        std::cout << "再次撤销操作失败" << std::endl;
    }
    
    std::cout << "=== 撤销功能测试完成 ===" << std::endl << std::endl;
}

void test_time_travel_functionality() {
    std::cout << "=== 时间旅行功能测试 ===" << std::endl;
    
    PersistentUnionFind uf(5);
    
    // 执行一些操作
    uf = uf.union_sets(0, 1, 0);
    uf = uf.union_sets(1, 2, 1);
    uf = uf.union_sets(3, 4, 0);
    
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    // 测试时间旅行
    if (uf.time_travel(1)) {
        std::cout << "时间旅行到版本1成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    } else {
        std::cout << "时间旅行失败" << std::endl;
    }
    
    // 测试时间旅行到更早版本
    if (uf.time_travel(0)) {
        std::cout << "时间旅行到版本0成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    } else {
        std::cout << "时间旅行失败" << std::endl;
    }
    
    std::cout << "=== 时间旅行功能测试完成 ===" << std::endl << std::endl;
}

void test_save_load_functionality() {
    std::cout << "=== 保存和加载功能测试 ===" << std::endl;
    
    PersistentUnionFind uf(5);
    
    // 执行一些操作
    uf = uf.union_sets(0, 1, 0);
    uf = uf.union_sets(1, 2, 1);
    uf = uf.union_sets(3, 4, 0);
    
    // 保存状态
    if (uf.save("test_state.bin")) {
        std::cout << "状态保存成功" << std::endl;
    } else {
        std::cout << "状态保存失败" << std::endl;
    }
    
    // 加载状态
    PersistentUnionFind loaded_uf = PersistentUnionFind::load("test_state.bin");
    if (loaded_uf.get_num_versions() > 0) {
        std::cout << "状态加载成功" << std::endl;
        std::cout << "加载后的版本数量: " << loaded_uf.get_num_versions() << std::endl;
        std::cout << "加载后的当前版本: " << loaded_uf.get_current_version() << std::endl;
    } else {
        std::cout << "状态加载失败" << std::endl;
    }
    
    std::cout << "=== 保存和加载功能测试完成 ===" << std::endl << std::endl;
}

int main() {
    std::cout << "=== 可持久化并查集自动测试程序 ===" << std::endl << std::endl;
    
    test_basic_functionality();
    test_undo_functionality();
    test_time_travel_functionality();
    test_save_load_functionality();
    
    std::cout << "=== 所有测试完成 ===" << std::endl;
    
    return 0;
}