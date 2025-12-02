#ifndef PERSISTENT_AC_H
#define PERSISTENT_AC_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <memory>
#include <algorithm>

using namespace std;

// 定义字符类型
using CharType = char;

// AC自动机节点结构
struct ACNode {
    // 子节点映射
    unordered_map<CharType, shared_ptr<ACNode>> children;
    // 失败指针
    shared_ptr<ACNode> fail;
    // 输出链接（用于快速匹配）
    shared_ptr<ACNode> output;
    // 节点ID
    int id;
    // 是否是模式串的结尾
    bool is_end;
    // 模式串ID列表（用于存储以该节点结尾的所有模式串）
    vector<int> pattern_ids;
    // 版本号
    int version;
    
    // 构造函数
    ACNode(int id = -1, bool is_end = false, int version = 0) 
        : id(id), is_end(is_end), version(version) {
        fail = nullptr;
        output = nullptr;
    }
    
    // 复制构造函数（用于持久化）
    ACNode(const ACNode& other) {
        // 复制子节点（深拷贝）
        for (const auto& pair : other.children) {
            children[pair.first] = make_shared<ACNode>(*pair.second);
        }
        // 复制失败指针（浅拷贝，因为失败指针指向其他节点）
        fail = other.fail;
        // 复制输出链接（浅拷贝）
        output = other.output;
        // 复制节点ID
        id = other.id;
        // 复制是否是模式串结尾
        is_end = other.is_end;
        // 复制模式串ID列表
        pattern_ids = other.pattern_ids;
        // 复制版本号
        version = other.version;
    }
};

// 可持久化AC自动机类
class PersistentAC {
public:
    // 构造函数
    PersistentAC() {
        // 创建根节点
        root_ = make_shared<ACNode>(0, false, 0);
        // 版本计数器
        version_ = 0;
    }
    
    // 插入模式串，返回新版本的根节点
    shared_ptr<ACNode> insert(const string& pattern, int id) {
        // 创建新版本的根节点（复制当前根节点）
        shared_ptr<ACNode> new_root = make_shared<ACNode>(*root_);
        // 版本号递增
        new_root->version = ++version_;
        
        // 从根节点开始插入模式串
        shared_ptr<ACNode> current = new_root;
        for (CharType c : pattern) {
            // 如果当前节点没有该字符的子节点，则创建一个新节点
            if (current->children.find(c) == current->children.end()) {
                current->children[c] = make_shared<ACNode>(-1, false, version_);
            } else {
                // 如果有该子节点，则创建一个新的副本（用于持久化）
                current->children[c] = make_shared<ACNode>(*current->children[c]);
                current->children[c]->version = version_;
            }
            // 移动到子节点
            current = current->children[c];
        }
        
        // 标记当前节点为模式串的结尾
        current->is_end = true;
        // 添加模式串ID
        current->pattern_ids.push_back(id);
        
        // 更新根节点为新版本
        root_ = new_root;
        
        // 返回新版本的根节点
        return new_root;
    }
    
    // 构建失败指针和输出链接
    void build_fail() {
        // 使用队列进行BFS
        queue<shared_ptr<ACNode>> q;
        
        // 初始化根节点的失败指针为nullptr
        root_->fail = nullptr;
        
        // 初始化根节点的所有子节点的失败指针为根节点
        for (auto& pair : root_->children) {
            pair.second->fail = root_;
            q.push(pair.second);
        }
        
        // BFS构建失败指针
        while (!q.empty()) {
            shared_ptr<ACNode> current = q.front();
            q.pop();
            
            // 遍历当前节点的所有子节点
            for (auto& pair : current->children) {
                CharType c = pair.first;
                shared_ptr<ACNode> child = pair.second;
                
                // 找到当前节点的失败指针
                shared_ptr<ACNode> fail_node = current->fail;
                
                // 沿着失败指针链查找，直到找到包含该字符的节点或到达根节点
                while (fail_node != nullptr && fail_node->children.find(c) == fail_node->children.end()) {
                    fail_node = fail_node->fail;
                }
                
                // 如果找到了包含该字符的节点，则子节点的失败指针指向该节点的子节点
                if (fail_node != nullptr) {
                    child->fail = fail_node->children[c];
                } else {
                    // 如果没有找到，则子节点的失败指针指向根节点
                    child->fail = root_;
                }
                
                // 设置输出链接
                if (child->fail->is_end) {
                    child->output = child->fail;
                } else {
                    child->output = child->fail->output;
                }
                
                // 将子节点加入队列
                q.push(child);
            }
        }
    }
    
    // 在指定版本下匹配文本
    vector<int> match(const string& text, shared_ptr<ACNode> version_root = nullptr) {
        // 如果没有指定版本根节点，则使用当前版本的根节点
        if (version_root == nullptr) {
            version_root = root_;
        }
        
        // 存储匹配结果
        vector<int> results;
        
        // 从根节点开始匹配
        shared_ptr<ACNode> current = version_root;
        
        for (CharType c : text) {
            // 沿着失败指针链查找，直到找到包含该字符的节点或到达根节点
            while (current != nullptr && current->children.find(c) == current->children.end()) {
                current = current->fail;
            }
            
            // 如果找到了包含该字符的节点，则移动到该节点
            if (current != nullptr) {
                current = current->children[c];
            } else {
                // 如果没有找到，则移动到根节点
                current = version_root;
            }
            
            // 检查当前节点是否是模式串的结尾
            shared_ptr<ACNode> temp = current;
            while (temp != nullptr) {
                if (temp->is_end) {
                    // 将所有匹配的模式串ID加入结果
                    for (int id : temp->pattern_ids) {
                        results.push_back(id);
                    }
                }
                // 沿着输出链接继续查找
                temp = temp->output;
            }
        }
        
        // 返回匹配结果
        return results;
    }
    
    // 删除模式串
    shared_ptr<ACNode> delete_pattern(int id) {
        // 创建新版本的根节点（复制当前根节点）
        shared_ptr<ACNode> new_root = make_shared<ACNode>(*root_);
        // 版本号递增
        new_root->version = ++version_;
        
        // 递归删除模式串
        delete_pattern_recursive(new_root, id);
        
        // 更新根节点为新版本
        root_ = new_root;
        
        // 返回新版本的根节点
        return new_root;
    }
    
    // 获取当前版本的根节点
    shared_ptr<ACNode> get_current_root() const {
        return root_;
    }
    
    // 获取当前版本号
    int get_current_version() const {
        return version_;
    }
    
private:
    // 递归删除模式串
    bool delete_pattern_recursive(shared_ptr<ACNode> node, int id) {
        // 如果当前节点是模式串的结尾，并且包含要删除的ID
        if (node->is_end) {
            // 查找要删除的ID
            auto it = find(node->pattern_ids.begin(), node->pattern_ids.end(), id);
            if (it != node->pattern_ids.end()) {
                // 删除该ID
                node->pattern_ids.erase(it);
                
                // 如果删除后没有其他ID，则标记为非结尾
                if (node->pattern_ids.empty()) {
                    node->is_end = false;
                }
            }
        }
        
        // 遍历所有子节点
        vector<CharType> to_remove;
        for (auto& pair : node->children) {
            CharType c = pair.first;
            shared_ptr<ACNode> child = pair.second;
            
            // 递归删除子节点中的模式串
            bool should_remove = delete_pattern_recursive(child, id);
            
            // 如果子节点应该被删除，则记录下来
            if (should_remove) {
                to_remove.push_back(c);
            }
        }
        
        // 删除需要删除的子节点
        for (CharType c : to_remove) {
            node->children.erase(c);
        }
        
        // 如果当前节点不是结尾，并且没有子节点，则应该被删除
        return !node->is_end && node->children.empty();
    }
    
    // 当前版本的根节点
    shared_ptr<ACNode> root_;
    // 版本计数器
    int version_;
};

#endif // PERSISTENT_AC_H