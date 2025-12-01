#include "PluginReloader.h"
#include "IPlugin.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <unordered_map>

// 插件实例映射 (插件名称 -> 插件实例)
std::unordered_map<std::string, IPlugin*> pluginInstances;

// 插件加载回调
void onPluginLoaded(const std::string& pluginName) {
    PluginInfo* pluginInfo = g_pluginReloader.getPluginInfo(pluginName);
    if (!pluginInfo) {
        return;
    }
    
    // 创建插件实例
    CreatePluginFunc createFunc = reinterpret_cast<CreatePluginFunc>(pluginInfo->createPluginFunc);
    IPlugin* plugin = createFunc();
    
    if (plugin) {
        pluginInstances[pluginName] = plugin;
        std::cout << "Plugin instance created: " << plugin->name() << std::endl;
    }
}

// 插件卸载回调
void onPluginUnloaded(const std::string& pluginName) {
    auto it = pluginInstances.find(pluginName);
    if (it != pluginInstances.end()) {
        // 销毁插件实例
        PluginInfo* pluginInfo = g_pluginReloader.getPluginInfo(pluginName);
        if (pluginInfo) {
            DestroyPluginFunc destroyFunc = reinterpret_cast<DestroyPluginFunc>(pluginInfo->destroyPluginFunc);
            destroyFunc(it->second);
        }
        
        pluginInstances.erase(it);
        std::cout << "Plugin instance destroyed: " << pluginName << std::endl;
    }
}

int main() {
    std::cout << "Plugin Hot Reload Demo" << std::endl;
    std::cout << "========================" << std::endl;
    
    // 初始化插件重载器
    if (!g_pluginReloader.initialize("plugins")) {
        std::cerr << "Failed to initialize plugin reloader" << std::endl;
        return 1;
    }
    
    // 注册插件回调
    g_pluginReloader.registerPluginLoadedCallback(onPluginLoaded);
    g_pluginReloader.registerPluginUnloadedCallback(onPluginUnloaded);
    
    // 加载所有插件实例
    std::vector<std::string> pluginNames = g_pluginReloader.getPluginNames();
    for (const std::string& pluginName : pluginNames) {
        onPluginLoaded(pluginName);
    }
    
    std::cout << "\nPress Ctrl+C to exit..." << std::endl;
    
    try {
        while (true) {
            // 检查插件变化
            g_pluginReloader.checkForChanges();
            
            // 调用所有插件的update方法
            for (auto& pair : pluginInstances) {
                pair.second->update();
            }
            
            // 等待1秒
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    
    // 清理插件实例
    for (auto& pair : pluginInstances) {
        PluginInfo* pluginInfo = g_pluginReloader.getPluginInfo(pair.first);
        if (pluginInfo) {
            DestroyPluginFunc destroyFunc = reinterpret_cast<DestroyPluginFunc>(pluginInfo->destroyPluginFunc);
            destroyFunc(pair.second);
        }
    }
    pluginInstances.clear();
    
    return 0;
}