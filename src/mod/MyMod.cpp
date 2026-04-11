#include "mod/MyMod.h"
#include "ll/api/mod/RegisterHelper.h"

namespace my_mod {

MyMod& MyMod::getInstance() {
    static MyMod instance;
    return instance;
}

bool MyMod::load() {
    return true;
}

bool MyMod::enable() {
    registerEvents();
    return true;
}

bool MyMod::disable() {
    return true;
}

} // namespace my_mod

LL_REGISTER_MOD(my_mod::MyMod, my_mod::MyMod::getInstance());