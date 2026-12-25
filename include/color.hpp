#pragma once

#include <lua.hpp>

namespace jon::color {
    int new_color(lua_State* L);

    void add_table(lua_State* L);
}
