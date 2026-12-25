#pragma once

#include <lua.hpp>

namespace jon::window {
    int init(lua_State* L);

    void add_table(lua_State* L);
}
