#pragma once

#include <string>
#include <unordered_map>
#include <chrono>
#include <vector>
#include <functional>

// 插件信息结构
struct PluginInfo {
    std::string path;                      // 插件文件路径
    void* moduleHandle;                    // 模块句柄
    uint64_t version;                      // 版本号
    std::chrono::system_clock::time_point lastModified;  // 最后修改时间
    
    // 插件导出函数
    void* createPluginFunc;                // createPlugin 函数指针
    void* destroyPluginFunc;                // destroyPlugin 函数指针
    
    PluginInfo() : moduleHandle(nullptr), version(0), 
                   createPluginFunc(nullptr), destroyPluginFunc(nullptr) {}
};

class PluginReloader {
public:
    PluginReloader();
    ~PluginReloader();
    
    // 初始化插件重载器，指定插件目录
    bool initialize(const std::string& pluginDirectory);
    
    // 检查插件目录中的文件变化
    void checkForChanges();
    
    // 获取插件信息
    PluginInfo* getPluginInfo(const std::string& pluginName);
    
    // 获取所有插件名称
    std::vector<std::string> getPluginNames() const;
    
    // 注册插件加载/卸载回调
    void registerPluginLoadedCallback(std::function<void(const std::string&)> callback);
    void registerPluginUnloadedCallback(std::function<void(const std::string&)> callback);
    
private:
    // 加载插件
    bool loadPlugin(const std::string& pluginPath);
    
    // 卸载插件
    bool unloadPlugin(const std::string& pluginName);
    
    // 检查文件是否已修改
    bool isFileModified(const std::string& filePath, 
                        const std::chrono::system_clock::time_point& lastModified);
    
    // 获取文件最后修改时间
    std::chrono::system_clock::time_point getFileLastModified(const std::string& filePath);
    
    // 插件目录
    std::string pluginDirectory_;
    
    // 插件信息映射 (插件名称 -> 插件信息)
    std::unordered_map<std::string, PluginInfo> plugins_;
    
    // 回调函数
    std::function<void(const std::string&)> pluginLoadedCallback_;
    std::function<void(const std::string&)> pluginUnloadedCallback_;
};

// 全局插件重载器实例
extern PluginReloader g_pluginReloader;