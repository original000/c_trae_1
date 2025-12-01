#pragma once

#include "../IPlugin.h"

class ExamplePlugin : public IPlugin {
public:
    ExamplePlugin();
    ~ExamplePlugin() override;
    
    std::string name() const override;
    void update() override;
    
private:
    int counter_;
};