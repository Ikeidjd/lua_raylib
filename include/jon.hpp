#pragma once

#include <utility>

#include <lua.hpp>

namespace jon {
    int get_field(lua_State* L, const char* field_name);
    int pcall(lua_State* L, int nargs = 0, int nresults = 0);
    void add_table(lua_State* L);

    template <typename Function>
    inline void add_functions_to_table(lua_State* L, std::pair<Function, const char*> function) {
        lua_pushcfunction(L, function.first);
        lua_setfield(L, -2, function.second);
    }

    template <typename Function, typename... Functions>
    inline void add_functions_to_table(lua_State* L, std::pair<Function, const char*> function, Functions... functions) {
        add_functions_to_table(L, function);
        add_functions_to_table(L, functions...);
    }
}
