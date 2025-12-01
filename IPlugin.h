#pragma once

#include <string>

class IPlugin {
public:
    virtual ~IPlugin() = default;
    virtual std::string name() const = 0;
    virtual void update() = 0;
};

// 插件导出函数类型
typedef IPlugin* (*CreatePluginFunc)();
typedef void (*DestroyPluginFunc)(IPlugin*);

// 插件导出函数名称
static const char* CREATE_PLUGIN_FUNC_NAME = "createPlugin";
static const char* DESTROY_PLUGIN_FUNC_NAME = "destroyPlugin";