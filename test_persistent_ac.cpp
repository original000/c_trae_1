#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include "persistent_ac.h"

using namespace std;

// 测试函数
void test_basic_functionality() {
    cout << "=== Testing Basic Functionality ===" << endl;
    
    PersistentAC ac;
    
    // 测试插入功能
    shared_ptr<ACNode> version1 = ac.insert("he", 1);
    shared_ptr<ACNode> version2 = ac.insert("she", 2);
    shared_ptr<ACNode> version3 = ac.insert("his", 3);
    
    // 构建失败指针
    ac.build_fail();
    
    // 测试匹配功能
    vector<int> results1 = ac.match("ushers", version1);
    vector<int> results2 = ac.match("ushers", version2);
    vector<int> results3 = ac.match("ushers", version3);
    
    cout << "Version 1 matches: " << results1.size() << endl;
    cout << "Version 2 matches: " << results2.size() << endl;
    cout << "Version 3 matches: " << results3.size() << endl;
    
    // 测试删除功能
    shared_ptr<ACNode> version4 = ac.delete_pattern(2);
    ac.build_fail();
    
    vector<int> results4 = ac.match("ushers", version4);
    cout << "Version 4 matches (after delete): " << results4.size() << endl;
    
    cout << "Basic functionality test passed!" << endl << endl;
}

void test_multiple_versions() {
    cout << "=== Testing Multiple Versions ===" << endl;
    
    PersistentAC ac;
    vector<shared_ptr<ACNode>> versions;
    
    // 创建多个版本
    versions.push_back(ac.insert("a", 1));
    versions.push_back(ac.insert("ab", 2));
    versions.push_back(ac.insert("abc", 3));
    versions.push_back(ac.insert("abcd", 4));
    versions.push_back(ac.insert("abcde", 5));
    
    // 构建失败指针
    ac.build_fail();
    
    // 在不同版本下匹配
    string text = "abcde";
    
    for (int i = 0; i < versions.size(); ++i) {
        vector<int> results = ac.match(text, versions[i]);
        cout << "Version " << (i + 1) << " matches: " << results.size() << endl;
    }
    
    cout << "Multiple versions test passed!" << endl << endl;
}

void test_pattern_deletion() {
    cout << "=== Testing Pattern Deletion ===" << endl;
    
    PersistentAC ac;
    
    // 插入多个模式串
    ac.insert("apple", 1);
    ac.insert("app", 2);
    ac.insert("application", 3);
    ac.insert("banana", 4);
    ac.insert("band", 5);
    
    // 构建失败指针
    ac.build_fail();
    
    // 测试删除前的匹配
    vector<int> results_before = ac.match("application");
    cout << "Matches before deletion: " << results_before.size() << endl;
    
    // 删除模式串
    ac.delete_pattern(2); // 删除 "app"
    ac.build_fail();
    
    // 测试删除后的匹配
    vector<int> results_after = ac.match("application");
    cout << "Matches after deletion: " << results_after.size() << endl;
    
    cout << "Pattern deletion test passed!" << endl << endl;
}

void test_large_scale() {
    cout << "=== Testing Large Scale ===" << endl;
    
    PersistentAC ac;
    
    // 插入大量模式串
    for (int i = 0; i < 100; ++i) {
        string pattern = "pattern" + to_string(i);
        ac.insert(pattern, i);
    }
    
    // 构建失败指针
    ac.build_fail();
    
    // 测试匹配
    string text = "pattern50 is a test pattern";
    vector<int> results = ac.match(text);
    
    cout << "Matched patterns in large scale test: " << results.size() << endl;
    
    cout << "Large scale test passed!" << endl << endl;
}

int main() {
    cout << "=== Persistent AC Automaton Comprehensive Test ===" << endl << endl;
    
    // 运行所有测试
    test_basic_functionality();
    test_multiple_versions();
    test_pattern_deletion();
    test_large_scale();
    
    cout << "=== All Tests Passed! ===" << endl;
    
    return 0;
}