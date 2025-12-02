#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>
#include <algorithm>

class PersistentUnionFind {
public:
    struct Version {
        std::vector<int> parent;
        std::vector<int> rank;
        std::vector<int> relation; // 用于食物链问题，relation[x]表示x到父节点的关系
        int timestamp;
    };

private:
    std::vector<Version> versions;
    int current_version;
    int size;

public:
    PersistentUnionFind(int n) : size(n), current_version(0) {
        Version initial;
        initial.parent.resize(n);
        initial.rank.resize(n, 1);
        initial.relation.resize(n, 0); // 初始时每个节点的关系为0（自己和自己的关系）
        initial.timestamp = 0;
        
        for (int i = 0; i < n; ++i) {
            initial.parent[i] = i;
        }
        
        versions.push_back(initial);
    }

    int find(int x, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (version < 0 || version >= versions.size()) {
            throw std::out_of_range("Invalid version number");
        }
        
        const Version& v = versions[version];
        
        if (v.parent[x] != x) {
            int root = find(v.parent[x], version);
            // 更新关系：x -> parent[x] -> root，所以x -> root的关系是relation[x] + relation[parent[x]]
            return root;
        }
        
        return x;
    }

    int find_with_relation(int x, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (version < 0 || version >= versions.size()) {
            throw std::out_of_range("Invalid version number");
        }
        
        const Version& v = versions[version];
        
        if (v.parent[x] != x) {
            int root = find_with_relation(v.parent[x], version);
            // 更新关系：x -> parent[x] -> root，所以x -> root的关系是relation[x] + relation[parent[x]]
            return root;
        }
        
        return x;
    }

    int get_relation(int x, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (version < 0 || version >= versions.size()) {
            throw std::out_of_range("Invalid version number");
        }
        
        const Version& v = versions[version];
        
        if (v.parent[x] != x) {
            int root = find_with_relation(v.parent[x], version);
            // 更新关系：x -> parent[x] -> root，所以x -> root的关系是relation[x] + relation[parent[x]]
            return (v.relation[x] + get_relation(v.parent[x], version)) % 3;
        }
        
        return v.relation[x];
    }

    PersistentUnionFind union_sets(int a, int b, int rel) {
        // rel表示a和b的关系：0表示同类，1表示a吃b，2表示b吃a
        PersistentUnionFind new_uf = *this;
        new_uf.current_version = versions.size();
        
        Version new_version = versions[current_version];
        new_version.timestamp = versions.size();
        
        int root_a = find(a);
        int root_b = find(b);
        
        if (root_a != root_b) {
            if (new_version.rank[root_a] < new_version.rank[root_b]) {
                std::swap(root_a, root_b);
                std::swap(a, b);
                rel = (3 - rel) % 3; // 关系反转
            }
            
            new_version.parent[root_b] = root_a;
            
            // 计算root_b到root_a的关系
            // a -> root_a: relation[a]
            // b -> root_b: relation[b]
            // a -> b: rel
            // 所以 root_b -> root_a = (relation[a] + rel - relation[b]) mod 3
            new_version.relation[root_b] = (new_version.relation[a] + rel - new_version.relation[b] + 3) % 3;
            
            if (new_version.rank[root_a] == new_version.rank[root_b]) {
                new_version.rank[root_a]++;
            }
        }
        
        new_uf.versions.push_back(new_version);
        return new_uf;
    }

    bool undo() {
        if (current_version > 0) {
            current_version--;
            return true;
        }
        return false;
    }

    bool time_travel(int version) {
        if (version >= 0 && version < versions.size()) {
            current_version = version;
            return true;
        }
        return false;
    }

    void save(const std::string& filename) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Could not open file for writing");
        }
        
        int num_versions = versions.size();
        file.write(reinterpret_cast<const char*>(&num_versions), sizeof(num_versions));
        
        for (const Version& v : versions) {
            int n = v.parent.size();
            file.write(reinterpret_cast<const char*>(&n), sizeof(n));
            file.write(reinterpret_cast<const char*>(v.parent.data()), n * sizeof(int));
            file.write(reinterpret_cast<const char*>(v.rank.data()), n * sizeof(int));
            file.write(reinterpret_cast<const char*>(v.relation.data()), n * sizeof(int));
            file.write(reinterpret_cast<const char*>(&v.timestamp), sizeof(v.timestamp));
        }
        
        file.close();
    }

    static PersistentUnionFind load(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Could not open file for reading");
        }
        
        int num_versions;
        file.read(reinterpret_cast<char*>(&num_versions), sizeof(num_versions));
        
        PersistentUnionFind uf(0); // 临时创建，后续会被覆盖
        uf.versions.clear();
        
        for (int i = 0; i < num_versions; ++i) {
            int n;
            file.read(reinterpret_cast<char*>(&n), sizeof(n));
            
            Version v;
            v.parent.resize(n);
            v.rank.resize(n);
            v.relation.resize(n);
            
            file.read(reinterpret_cast<char*>(v.parent.data()), n * sizeof(int));
            file.read(reinterpret_cast<char*>(v.rank.data()), n * sizeof(int));
            file.read(reinterpret_cast<char*>(v.relation.data()), n * sizeof(int));
            file.read(reinterpret_cast<char*>(&v.timestamp), sizeof(v.timestamp));
            
            uf.versions.push_back(v);
        }
        
        file.close();
        
        if (!uf.versions.empty()) {
            uf.size = uf.versions[0].parent.size();
            uf.current_version = uf.versions.size() - 1;
        }
        
        return uf;
    }

    int get_current_version() const {
        return current_version;
    }

    int get_num_versions() const {
        return versions.size();
    }

    // 检查两个节点是否在同一集合中
    bool is_same(int a, int b, int version = -1) const {
        return find(a, version) == find(b, version);
    }

    // 检查关系是否正确
    bool check_relation(int a, int b, int expected_rel, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (is_same(a, b, version)) {
            int actual_rel = (get_relation(a, version) - get_relation(b, version) + 3) % 3;
            return actual_rel == expected_rel;
        }
        
        return false; // 不在同一集合中，关系无法确定
    }
};

// 食物链问题解决方案
void solve_food_chain() {
    int n, k;
    std::cout << "请输入动物数量n和操作次数k: ";
    std::cin >> n >> k;
    
    PersistentUnionFind uf(n + 1); // 动物编号从1到n
    int false_statements = 0;
    
    std::cout << "请输入k个操作: " << std::endl;
    for (int i = 0; i < k; ++i) {
        int op, a, b;
        std::cin >> op >> a >> b;
        
        // 检查是否有非法编号
        if (a < 1 || a > n || b < 1 || b > n) {
            false_statements++;
            std::cout << "第" << i + 1 << "个操作非法: 编号超出范围" << std::endl;
            continue;
        }
        
        // 检查是否是自己吃自己
        if (op == 2 && a == b) {
            false_statements++;
            std::cout << "第" << i + 1 << "个操作非法: 自己不能吃自己" << std::endl;
            continue;
        }
        
        // 检查当前版本中的关系
        if (uf.is_same(a, b)) {
            int actual_rel = (uf.get_relation(a) - uf.get_relation(b) + 3) % 3;
            int expected_rel = (op == 1) ? 0 : 1;
            
            if (actual_rel != expected_rel) {
                false_statements++;
                std::cout << "第" << i + 1 << "个操作非法: 与已知关系矛盾" << std::endl;
                continue;
            }
        }
        
        // 执行合并操作
        uf = uf.union_sets(a, b, (op == 1) ? 0 : 1);
        std::cout << "第" << i + 1 << "个操作成功执行，当前版本: " << uf.get_current_version() << std::endl;
    }
    
    std::cout << "总共有" << false_statements << "个非法操作" << std::endl;
    
    // 演示版本回溯功能
    std::cout << "\n=== 版本回溯演示 ===" << std::endl;
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    // 撤销一次操作
    if (uf.undo()) {
        std::cout << "撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    }
    
    // 时间旅行到特定版本
    int target_version = 2;
    if (uf.time_travel(target_version)) {
        std::cout << "时间旅行到版本" << target_version << "成功" << std::endl;
    }
    
    // 保存到文件
    uf.save("food_chain_state.bin");
    std::cout << "状态已保存到food_chain_state.bin" << std::endl;
    
    // 从文件加载
    PersistentUnionFind loaded_uf = PersistentUnionFind::load("food_chain_state.bin");
    std::cout << "从文件加载成功，版本数量: " << loaded_uf.get_num_versions() << std::endl;
}

#ifndef PERSISTENT_UNION_FIND_TEST
int main() {
    std::cout << "=== 可持久化并查集演示程序 ===" << std::endl;
    std::cout << "1. 解决食物链问题" << std::endl;
    std::cout << "2. 基本功能测试" << std::endl;
    std::cout << "请选择操作: ";
    
    int choice;
    std::cin >> choice;
    
    if (choice == 1) {
        solve_food_chain();
    } else if (choice == 2) {
        // 基本功能测试
        PersistentUnionFind uf(5);
        
        std::cout << "初始版本: " << uf.get_current_version() << std::endl;
        
        // 执行一些合并操作
        uf = uf.union_sets(0, 1, 0); // 0和1是同类
        std::cout << "合并0和1后版本: " << uf.get_current_version() << std::endl;
        
        uf = uf.union_sets(1, 2, 1); // 1吃2
        std::cout << "合并1和2后版本: " << uf.get_current_version() << std::endl;
        
        uf = uf.union_sets(3, 4, 0); // 3和4是同类
        std::cout << "合并3和4后版本: " << uf.get_current_version() << std::endl;
        
        // 检查关系
        std::cout << "0和2的关系: " << (uf.get_relation(0) - uf.get_relation(2) + 3) % 3 << std::endl;
        
        // 撤销操作
        uf.undo();
        std::cout << "撤销后版本: " << uf.get_current_version() << std::endl;
        
        // 时间旅行
        uf.time_travel(1);
        std::cout << "时间旅行到版本1后: " << uf.get_current_version() << std::endl;
        
        // 保存和加载
        uf.save("test_state.bin");
        PersistentUnionFind loaded_uf = PersistentUnionFind::load("test_state.bin");
        std::cout << "加载后的版本数量: " << loaded_uf.get_num_versions() << std::endl;
    } else {
        std::cout << "无效选择" << std::endl;
    }
    
    return 0;
}
#endif