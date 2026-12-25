#include "graphics.hpp"

#include <raylib.h>

#include "jon.hpp"

namespace jon::graphics {
    int rect(lua_State* L) {
        constexpr int rect = 1;
        constexpr int color = 2;

        lua_checkstack(L, 8);

        lua_getfield(L, rect, "x");
        int x = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect, "y");
        int y = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect, "w");
        int w = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect, "h");
        int h = (int) lua_tonumber(L, -1);

        lua_getfield(L, color, "r");
        unsigned char r = (unsigned char) lua_tointeger(L, -1);
        lua_getfield(L, color, "g");
        unsigned char g = (unsigned char) lua_tointeger(L, -1);
        lua_getfield(L, color, "b");
        unsigned char b = (unsigned char) lua_tointeger(L, -1);
        lua_getfield(L, color, "a");
        unsigned char a = (unsigned char) lua_tointeger(L, -1);

        DrawRectangle(x, y, w, h, Color { r, g, b, a });
        return 0;
    }

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L, std::pair { rect, "rect" });

        lua_setfield(L, -2, "graphics");
    }
}
