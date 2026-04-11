#include "MyMod.h"
#include "ll/api/plugin/Plugin.h"
#include "ll/api/plugin/RegisterHelper.h"

namespace {
struct PluginInstance {
    static PluginInstance& getInstance() {
        static PluginInstance instance;
        return instance;
    }
    bool load(ll::plugin::Plugin& self) {
        return true;
    }
    bool enable(ll::plugin::Plugin& self) {
        registerEvents();
        return true;
    }
    bool disable(ll::plugin::Plugin& self) {
        return true;
    }
};
}

LL_REGISTER_PLUGIN(PluginInstance, PluginInstance::getInstance());