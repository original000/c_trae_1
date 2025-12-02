#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "persistent_ac.h"

using namespace std;

int main() {
    cout << "=== Persistent AC Automaton Demo ===" << endl;
    
    // 创建可持久化AC自动机
    PersistentAC ac;
    
    // 版本1：添加模式串 "he" 和 "she"
    cout << "\nVersion 1: Adding patterns 'he' (id=1) and 'she' (id=2)" << endl;
    shared_ptr<ACNode> version1 = ac.insert("he", 1);
    version1 = ac.insert("she", 2);
    ac.build_fail();
    
    // 版本2：添加模式串 "his"
    cout << "\nVersion 2: Adding pattern 'his' (id=3)" << endl;
    shared_ptr<ACNode> version2 = ac.insert("his", 3);
    ac.build_fail();
    
    // 在版本1下匹配文本 "ushers"
    cout << "\nMatching 'ushers' in Version 1:" << endl;
    vector<int> results1 = ac.match("ushers", version1);
    if (results1.empty()) {
        cout << "No matches found" << endl;
    } else {
        cout << "Matched pattern IDs: ";
        for (int id : results1) {
            cout << id << " ";
        }
        cout << endl;
    }
    
    // 在版本2下匹配文本 "ushers"
    cout << "\nMatching 'ushers' in Version 2:" << endl;
    vector<int> results2 = ac.match("ushers", version2);
    if (results2.empty()) {
        cout << "No matches found" << endl;
    } else {
        cout << "Matched pattern IDs: ";
        for (int id : results2) {
            cout << id << " ";
        }
        cout << endl;
    }
    
    // 测试删除功能
    cout << "\nTesting delete function: deleting pattern with id=2 ('she')" << endl;
    shared_ptr<ACNode> version3 = ac.delete_pattern(2);
    ac.build_fail();
    
    // 在版本3下匹配文本 "ushers"
    cout << "\nMatching 'ushers' in Version 3 (after deleting 'she'):" << endl;
    vector<int> results3 = ac.match("ushers", version3);
    if (results3.empty()) {
        cout << "No matches found" << endl;
    } else {
        cout << "Matched pattern IDs: ";
        for (int id : results3) {
            cout << id << " ";
        }
        cout << endl;
    }
    
    // 测试在不同版本下的匹配结果
    cout << "\n=== Summary of Matches ===" << endl;
    cout << "Version 1 (he, she): " << results1.size() << " matches" << endl;
    cout << "Version 2 (he, she, his): " << results2.size() << " matches" << endl;
    cout << "Version 3 (he, his): " << results3.size() << " matches" << endl;
    
    cout << "\n=== Demo Complete ===" << endl;
    
    return 0;
}