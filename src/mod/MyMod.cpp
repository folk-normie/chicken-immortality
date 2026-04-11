
#include "MyMod.h"
#include "ll/api/plugin/PluginManager.h"

namespace {
struct MyMod {
    static MyMod& getInstance() {
        static MyMod instance;
        return instance;
    }

    bool load() {
        return true;
    }

    bool enable() {
        registerEvents();
        return true;
    }

    bool disable() {
        return true;
    }
};
}

LL_REGISTER_PLUGIN(MyMod, MyMod::getInstance());