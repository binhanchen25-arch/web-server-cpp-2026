#include "my_module.h"
#include "hilar/config.h"
#include "hilar/log.h"

namespace name_space {

static hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

MyModule::MyModule()
    :hilar::Module("project_name", "1.0", "") {
}

bool MyModule::onLoad() {
    HILAR_LOG_INFO(g_logger) << "onLoad";
    return true;
}

bool MyModule::onUnload() {
    HILAR_LOG_INFO(g_logger) << "onUnload";
    return true;
}

bool MyModule::onServerReady() {
    HILAR_LOG_INFO(g_logger) << "onServerReady";
    return true;
}

bool MyModule::onServerUp() {
    HILAR_LOG_INFO(g_logger) << "onServerUp";
    return true;
}

}

extern "C" {

hilar::Module* CreateModule() {
    hilar::Module* module = new name_space::MyModule;
    HILAR_LOG_INFO(name_space::g_logger) << "CreateModule " << module;
    return module;
}

void DestoryModule(hilar::Module* module) {
    HILAR_LOG_INFO(name_space::g_logger) << "CreateModule " << module;
    delete module;
}

}
