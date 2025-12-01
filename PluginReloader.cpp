#include "PluginReloader.h"
#include "IPlugin.h"
#include <Windows.h>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>

PluginReloader g_pluginReloader;

PluginReloader::PluginReloader() {
}

PluginReloader::~PluginReloader() {
    // 卸载所有插件
    for (auto& pair : plugins_) {
        unloadPlugin(pair.first);
    }
    plugins_.clear();
}

// 辅助函数：检查目录是否存在
bool directoryExists(const std::string& path) {
    DWORD dwAttrib = GetFileAttributesA(path.c_str());
    return (dwAttrib != INVALID_FILE_ATTRIBUTES && (dwAttrib & FILE_ATTRIBUTE_DIRECTORY));
}

// 辅助函数：获取目录中的所有.dll文件
std::vector<std::string> getDllFilesInDirectory(const std::string& directory) {
    std::vector<std::string> dllFiles;
    std::string searchPath = directory + "\\*.dll";
    
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
    
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            // 跳过目录
            if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                std::string filePath = directory + "\\" + findData.cFileName;
                dllFiles.push_back(filePath);
            }
        } while (FindNextFileA(hFind, &findData));
        
        FindClose(hFind);
    }
    
    return dllFiles;
}

// 辅助函数：从文件路径中获取文件名（不含扩展名）
std::string getFileNameWithoutExtension(const std::string& filePath) {
    std::string fileName = filePath;
    
    // 找到最后一个反斜杠的位置
    size_t lastBackslash = fileName.find_last_of('\\');
    if (lastBackslash != std::string::npos) {
        fileName = fileName.substr(lastBackslash + 1);
    }
    
    // 找到最后一个点的位置
    size_t lastDot = fileName.find_last_of('.');
    if (lastDot != std::string::npos) {
        fileName = fileName.substr(0, lastDot);
    }
    
    return fileName;
}

bool PluginReloader::initialize(const std::string& pluginDirectory) {
    pluginDirectory_ = pluginDirectory;
    
    // 检查插件目录是否存在
    if (!directoryExists(pluginDirectory_)) {
        std::cerr << "Plugin directory does not exist: " << pluginDirectory_ << std::endl;
        return false;
    }
    
    // 加载所有.dll插件
    std::vector<std::string> dllFiles = getDllFilesInDirectory(pluginDirectory_);
    for (const std::string& pluginPath : dllFiles) {
        if (!loadPlugin(pluginPath)) {
            std::cerr << "Failed to load plugin: " << pluginPath << std::endl;
        }
    }
    
    return true;
}

void PluginReloader::checkForChanges() {
    // 检查插件目录中的所有.dll文件
    std::vector<std::string> currentPlugins;
    
    std::vector<std::string> dllFiles = getDllFilesInDirectory(pluginDirectory_);
    for (const std::string& pluginPath : dllFiles) {
        std::string pluginName = getFileNameWithoutExtension(pluginPath);
        
        currentPlugins.push_back(pluginName);
        
        // 检查插件是否已加载
        auto it = plugins_.find(pluginName);
        if (it != plugins_.end()) {
            // 检查文件是否已修改
            if (isFileModified(pluginPath, it->second.lastModified)) {
                std::cout << "Plugin changed: " << pluginName << std::endl;
                
                // 卸载旧插件
                unloadPlugin(pluginName);
                
                // 加载新插件
                loadPlugin(pluginPath);
            }
        } else {
            // 加载新插件
            std::cout << "New plugin found: " << pluginName << std::endl;
            loadPlugin(pluginPath);
        }
    }
    
    // 检查是否有插件被删除
    for (auto it = plugins_.begin(); it != plugins_.end();) {
        if (std::find(currentPlugins.begin(), currentPlugins.end(), it->first) == currentPlugins.end()) {
            std::cout << "Plugin removed: " << it->first << std::endl;
            unloadPlugin(it->first);
            it = plugins_.erase(it);
        } else {
            ++it;
        }
    }
}

PluginInfo* PluginReloader::getPluginInfo(const std::string& pluginName) {
    auto it = plugins_.find(pluginName);
    if (it != plugins_.end()) {
        return &it->second;
    }
    return nullptr;
}

std::vector<std::string> PluginReloader::getPluginNames() const {
    std::vector<std::string> names;
    for (const auto& pair : plugins_) {
        names.push_back(pair.first);
    }
    return names;
}

void PluginReloader::registerPluginLoadedCallback(std::function<void(const std::string&)> callback) {
    pluginLoadedCallback_ = callback;
}

void PluginReloader::registerPluginUnloadedCallback(std::function<void(const std::string&)> callback) {
    pluginUnloadedCallback_ = callback;
}

bool PluginReloader::loadPlugin(const std::string& pluginPath) {
    // 加载模块
    void* moduleHandle = LoadLibraryA(pluginPath.c_str());
    if (!moduleHandle) {
        std::cerr << "Failed to load library: " << pluginPath << ", Error: " << GetLastError() << std::endl;
        return false;
    }
    
    // 获取插件名称
    std::string pluginName = getFileNameWithoutExtension(pluginPath);
    
    // 获取导出函数
    void* createPluginFunc = reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(moduleHandle), CREATE_PLUGIN_FUNC_NAME));
    void* destroyPluginFunc = reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(moduleHandle), DESTROY_PLUGIN_FUNC_NAME));
    
    if (!createPluginFunc || !destroyPluginFunc) {
        std::cerr << "Failed to get plugin export functions: " << pluginName << ", Error: " << GetLastError() << std::endl;
        FreeLibrary(static_cast<HMODULE>(moduleHandle));
        return false;
    }
    
    // 创建插件信息
    PluginInfo pluginInfo;
    pluginInfo.path = pluginPath;
    pluginInfo.moduleHandle = moduleHandle;
    pluginInfo.version = std::chrono::system_clock::now().time_since_epoch().count();
    pluginInfo.lastModified = getFileLastModified(pluginPath);
    pluginInfo.createPluginFunc = createPluginFunc;
    pluginInfo.destroyPluginFunc = destroyPluginFunc;
    
    // 添加到插件映射
    plugins_[pluginName] = pluginInfo;
    
    std::cout << "Plugin loaded: " << pluginName << " (version: " << pluginInfo.version << ")" << std::endl;
    
    // 调用加载回调
    if (pluginLoadedCallback_) {
        pluginLoadedCallback_(pluginName);
    }
    
    return true;
}

bool PluginReloader::unloadPlugin(const std::string& pluginName) {
    auto it = plugins_.find(pluginName);
    if (it == plugins_.end()) {
        return false;
    }
    
    // 释放模块
    if (it->second.moduleHandle) {
        if (!FreeLibrary(static_cast<HMODULE>(it->second.moduleHandle))) {
            std::cerr << "Failed to free library: " << pluginName << ", Error: " << GetLastError() << std::endl;
            return false;
        }
    }
    
    std::cout << "Plugin unloaded: " << pluginName << std::endl;
    
    // 调用卸载回调
    if (pluginUnloadedCallback_) {
        pluginUnloadedCallback_(pluginName);
    }
    
    return true;
}

bool PluginReloader::isFileModified(const std::string& filePath, 
                                        const std::chrono::system_clock::time_point& lastModified) {
    std::chrono::system_clock::time_point currentModified = getFileLastModified(filePath);
    return currentModified > lastModified;
}

std::chrono::system_clock::time_point PluginReloader::getFileLastModified(const std::string& filePath) {
    WIN32_FILE_ATTRIBUTE_DATA fileAttr;
    if (!GetFileAttributesExA(filePath.c_str(), GetFileExInfoStandard, &fileAttr)) {
        return std::chrono::system_clock::time_point();
    }
    
    FILETIME ft = fileAttr.ftLastWriteTime;
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    
    return std::chrono::system_clock::from_time_t(uli.QuadPart / 10000000ULL - 11644473600ULL);
}