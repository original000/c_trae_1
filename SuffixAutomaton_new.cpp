#include "SuffixAutomaton_new.h"
#include <queue>
#include <iostream>

SuffixAutomaton::SuffixAutomaton() {
    states.emplace_back(0);
    last = 0;
}

void SuffixAutomaton::sa_extend(char c) {
    int p = last;
    int curr = states.size();
    states.emplace_back(states[last].length + 1);
    states[curr].cnt = 1;
    
    while (p != -1 && states[p].transitions.find(c) == states[p].transitions.end()) {
        states[p].transitions[c] = curr;
        p = states[p].link;
    }
    
    if (p == -1) {
        states[curr].link = 0;
    } else {
        int q = states[p].transitions[c];
        if (states[p].length + 1 == states[q].length) {
            states[curr].link = q;
        } else {
            int clone = states.size();
            states.push_back(states[q]);
            states[clone].length = states[p].length + 1;
            states[clone].cnt = 0;
            
            while (p != -1 && states[p].transitions[c] == q) {
                states[p].transitions[c] = clone;
                p = states[p].link;
            }
            
            states[q].link = clone;
            states[curr].link = clone;
        }
    }
    
    last = curr;
}

void SuffixAutomaton::add_string(const std::string& s) {
    for (char c : s) {
        sa_extend(c);
    }
    
    // Update cnt for all states
    int n = states.size();
    std::vector<int> order(n);
    for (int i = 0; i < n; ++i) {
        order[i] = i;
    }
    std::sort(order.begin(), order.end(), [this](int a, int b) {
        return states[a].length > states[b].length;
    });
    
    for (int u : order) {
        if (states[u].link != -1) {
            states[states[u].link].cnt += states[u].cnt;
        }
    }
}

int SuffixAutomaton::find_end_state(const std::string& pattern) const {
    int current = 0;
    for (char c : pattern) {
        auto it = states[current].transitions.find(c);
        if (it == states[current].transitions.end()) {
            return -1;
        }
        current = it->second;
    }
    return current;
}

std::vector<int> SuffixAutomaton::find_all_occurrences(const std::string& pattern) const {
    std::vector<int> occurrences;
    int end_state = find_end_state(pattern);
    
    if (end_state == -1) {
        return occurrences;
    }
    
    // This is a simplified version that returns the count instead of actual positions
    // For actual positions, we need to store endpos for each state
    occurrences.push_back(states[end_state].cnt);
    
    return occurrences;
}

std::string SuffixAutomaton::longest_common_substring(const std::string& s) const {
    int current = 0; // 当前状态
    int current_length = 0; // 当前匹配的长度
    int max_length = 0; // 最长公共子串的长度
    int best_end = 0; // 最长公共子串的结束位置
    
    for (int i = 0; i < s.size(); ++i) {
        char c = s[i];
        
        // 尝试扩展当前匹配
        auto it = states[current].transitions.find(c);
        if (it != states[current].transitions.end()) {
            current = it->second;
            current_length++;
        } else {
            // 如果扩展失败，沿着后缀链接回退
            while (current != -1) {
                auto link_it = states[current].transitions.find(c);
                if (link_it != states[current].transitions.end()) {
                    current = link_it->second;
                    current_length = states[current].length + 1;
                    break;
                }
                current = states[current].link;
            }
            
            // 如果所有后缀链接都尝试过了，重置到初始状态
            if (current == -1) {
                current = 0;
                current_length = 0;
            }
        }
        
        // 更新最长公共子串的信息
        if (current_length > max_length) {
            // 确保我们找到的子串确实在自动机中
            int temp_current = current;
            int temp_length = current_length;
            
            // 检查是否可以沿着后缀链接找到真正存在的子串
            while (temp_current != -1 && temp_length > 0) {
                if (states[temp_current].length >= temp_length) {
                    max_length = temp_length;
                    best_end = i;
                    break;
                }
                temp_length--;
                temp_current = states[temp_current].link;
            }
        }
    }
    
    // 如果没有找到任何公共子串，返回空字符串
    if (max_length == 0) {
        return "";
    }
    
    // 计算最长公共子串的起始位置
    int start = best_end - max_length + 1;
    
    // 确保起始位置不会小于0
    if (start < 0) {
        start = 0;
    }
    
    // 提取并返回最长公共子串
    return s.substr(start, max_length);
}

int SuffixAutomaton::count_occurrences(const std::string& pattern) const {
    int end_state = find_end_state(pattern);
    
    if (end_state == -1) {
        return 0;
    }
    
    return states[end_state].cnt;
}