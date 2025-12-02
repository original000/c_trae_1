#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>
#include <algorithm>

// 直接定义PersistentUnionFind类，不包含main函数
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
            // 注意：这里我们需要返回root，但关系信息会在union时处理
            return root;
        }
        return x;
    }

    // 获取节点x到根节点的关系
    int get_relation(int x, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (version < 0 || version >= versions.size()) {
            throw std::out_of_range("Invalid version number");
        }
        
        const Version& v = versions[version];
        
        if (v.parent[x] != x) {
            int root_relation = get_relation(v.parent[x], version);
            return (v.relation[x] + root_relation) % 3;
        }
        return 0; // 根节点到自身的关系为0
    }

    // 合并两个集合，返回新的版本
    PersistentUnionFind union_sets(int x, int y, int relation, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (version < 0 || version >= versions.size()) {
            throw std::out_of_range("Invalid version number");
        }
        
        PersistentUnionFind result(*this);
        const Version& v = versions[version];
        
        int root_x = find(x, version);
        int root_y = find(y, version);
        
        if (root_x != root_y) {
            // 创建新版本
            Version new_version = v;
            
            // 按秩合并
            if (v.rank[root_x] < v.rank[root_y]) {
                new_version.parent[root_x] = root_y;
                // 计算root_x到root_y的关系
                // x -> root_x -> root_y -> y
                // relation(x, y) = relation(x, root_x) + relation(root_x, root_y) + relation(root_y, y)
                // relation(x, y) = get_relation(x) + relation(root_x, root_y) - get_relation(y)
                // relation(root_x, root_y) = relation(x, y) - get_relation(x) + get_relation(y)
                new_version.relation[root_x] = (relation - get_relation(x, version) + get_relation(y, version)) % 3;
                if (new_version.relation[root_x] < 0) {
                    new_version.relation[root_x] += 3;
                }
            } else {
                new_version.parent[root_y] = root_x;
                // 计算root_y到root_x的关系
                // y -> root_y -> root_x -> x
                // relation(y, x) = relation(y, root_y) + relation(root_y, root_x) + relation(root_x, x)
                // relation(y, x) = get_relation(y) + relation(root_y, root_x) - get_relation(x)
                // relation(root_y, root_x) = relation(y, x) - get_relation(y) + get_relation(x)
                new_version.relation[root_y] = (relation - get_relation(y, version) + get_relation(x, version)) % 3;
                if (new_version.relation[root_y] < 0) {
                    new_version.relation[root_y] += 3;
                }
                
                if (v.rank[root_x] == v.rank[root_y]) {
                    new_version.rank[root_x]++;
                }
            }
            
            new_version.timestamp = versions.size();
            result.versions.push_back(new_version);
            result.current_version = versions.size();
        }
        
        return result;
    }

    // 检查两个节点是否在同一集合
    bool is_same(int x, int y, int version = -1) const {
        if (version == -1) {
            version = current_version;
        }
        
        if (version < 0 || version >= versions.size()) {
            throw std::out_of_range("Invalid version number");
        }
        
        return find(x, version) == find(y, version);
    }

    // 撤销上一次操作
    bool undo() {
        if (current_version > 0) {
            current_version--;
            return true;
        }
        return false;
    }

    // 时间旅行到指定版本
    bool time_travel(int version) {
        if (version >= 0 && version < versions.size()) {
            current_version = version;
            return true;
        }
        return false;
    }

    // 获取当前版本号
    int get_current_version() const {
        return current_version;
    }

    // 获取版本数量
    int get_num_versions() const {
        return versions.size();
    }

    // 保存状态到文件
    void save(const std::string& filename) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file for saving");
        }
        
        // 保存版本数量
        int num_versions = versions.size();
        file.write(reinterpret_cast<const char*>(&num_versions), sizeof(num_versions));
        
        // 保存当前版本
        file.write(reinterpret_cast<const char*>(&current_version), sizeof(current_version));
        
        // 保存每个版本
        for (const auto& version : versions) {
            // 保存timestamp
            file.write(reinterpret_cast<const char*>(&version.timestamp), sizeof(version.timestamp));
            
            // 保存parent数组
            int parent_size = version.parent.size();
            file.write(reinterpret_cast<const char*>(&parent_size), sizeof(parent_size));
            file.write(reinterpret_cast<const char*>(version.parent.data()), parent_size * sizeof(int));
            
            // 保存rank数组
            int rank_size = version.rank.size();
            file.write(reinterpret_cast<const char*>(&rank_size), sizeof(rank_size));
            file.write(reinterpret_cast<const char*>(version.rank.data()), rank_size * sizeof(int));
            
            // 保存relation数组
            int relation_size = version.relation.size();
            file.write(reinterpret_cast<const char*>(&relation_size), sizeof(relation_size));
            file.write(reinterpret_cast<const char*>(version.relation.data()), relation_size * sizeof(int));
        }
        
        file.close();
    }

    // 从文件加载状态
    static PersistentUnionFind load(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file for loading");
        }
        
        // 读取版本数量
        int num_versions;
        file.read(reinterpret_cast<char*>(&num_versions), sizeof(num_versions));
        
        // 读取当前版本
        int current_version;
        file.read(reinterpret_cast<char*>(&current_version), sizeof(current_version));
        
        // 创建临时对象
        PersistentUnionFind result(0);
        result.versions.clear();
        
        // 读取每个版本
        for (int i = 0; i < num_versions; ++i) {
            Version version;
            
            // 读取timestamp
            file.read(reinterpret_cast<char*>(&version.timestamp), sizeof(version.timestamp));
            
            // 读取parent数组
            int parent_size;
            file.read(reinterpret_cast<char*>(&parent_size), sizeof(parent_size));
            version.parent.resize(parent_size);
            file.read(reinterpret_cast<char*>(version.parent.data()), parent_size * sizeof(int));
            
            // 读取rank数组
            int rank_size;
            file.read(reinterpret_cast<char*>(&rank_size), sizeof(rank_size));
            version.rank.resize(rank_size);
            file.read(reinterpret_cast<char*>(version.rank.data()), rank_size * sizeof(int));
            
            // 读取relation数组
            int relation_size;
            file.read(reinterpret_cast<char*>(&relation_size), sizeof(relation_size));
            version.relation.resize(relation_size);
            file.read(reinterpret_cast<char*>(version.relation.data()), relation_size * sizeof(int));
            
            result.versions.push_back(version);
        }
        
        result.current_version = current_version;
        result.size = result.versions[0].parent.size();
        
        file.close();
        return result;
    }
};

// 测试函数
void test_persistent_union_find() {
    std::cout << "=== 可持久化并查集功能测试 ===" << std::endl;
    
    // 创建可持久化并查集实例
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
    
    // 测试撤销功能
    std::cout << "\n=== 撤销功能测试 ===" << std::endl;
    std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    
    if (uf.undo()) {
        std::cout << "撤销操作成功，当前版本: " << uf.get_current_version() << std::endl;
    } else {
        std::cout << "撤销操作失败" << std::endl;
    }
    
    // 测试时间旅行功能
    std::cout << "\n=== 时间旅行功能测试 ===" << std::endl;
    if (uf.time_travel(1)) {
        std::cout << "时间旅行到版本1成功" << std::endl;
        std::cout << "当前版本: " << uf.get_current_version() << std::endl;
    } else {
        std::cout << "时间旅行失败" << std::endl;
    }
    
    // 测试保存和加载功能
    std::cout << "\n=== 保存和加载功能测试 ===" << std::endl;
    uf.save("test_state.bin");
    std::cout << "状态保存成功" << std::endl;
    
    PersistentUnionFind loaded_uf = PersistentUnionFind::load("test_state.bin");
    if (loaded_uf.get_num_versions() > 0) {
        std::cout << "状态加载成功" << std::endl;
        std::cout << "加载后的版本数量: " << loaded_uf.get_num_versions() << std::endl;
        std::cout << "加载后的当前版本: " << loaded_uf.get_current_version() << std::endl;
    } else {
        std::cout << "状态加载失败" << std::endl;
    }
    
    std::cout << "\n=== 所有测试完成 ===" << std::endl;
}

// 主函数
int main() {
    test_persistent_union_find();
    return 0;
}