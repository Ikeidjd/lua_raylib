#include "jon.hpp"

#include "window.hpp"
#include "types.hpp"
#include "draw.hpp"
#include "math.hpp"
#include "keyboard.hpp"

namespace jon {
    int get_field(lua_State* L, const char* field_name) {
        lua_getglobal(L, "jon");
        int type = lua_getfield(L, -1, field_name);
        lua_remove(L, -2);
        return type;
    }

    int pcall(lua_State* L, int nargs, int nresults) {
        return lua_pcall(L, nargs, nresults, 0);
    }

    void add_table(lua_State* L) {
        // Adding the jon table
        lua_newtable(L);
        lua_setglobal(L, "jon");
        lua_getglobal(L, "jon");

        // Adding the subtables
        // This requires the jon table to be at the top of the lua stack
        jon::window::add_table(L);
        jon::types::add_table(L);
        jon::draw::add_table(L);
        jon::math::add_table(L);
        jon::keyboard::add_table(L);

        // Popping the jon table
        lua_pop(L, 1);
    }
}
