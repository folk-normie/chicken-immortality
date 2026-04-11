#include "MyMod.h"
#include "ll/api/plugin/NativePlugin.h"
#include "ll/api/plugin/RegisterHelper.h"

namespace {
struct PluginInstance {
    static PluginInstance& getInstance() {
        static PluginInstance instance;
        return instance;
    }
    bool load(ll::plugin::NativePlugin& self) {
        return true;
    }
    bool enable(ll::plugin::NativePlugin& self) {
        registerEvents();
        return true;
    }
    bool disable(ll::plugin::NativePlugin& self) {
        return true;
    }
};
}

LL_REGISTER_PLUGIN(PluginInstance, PluginInstance::getInstance());