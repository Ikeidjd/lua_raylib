#include "draw.hpp"

#include <raylib.h>

#include "jon.hpp"

namespace jon::draw {
    static int rect(lua_State* L) {
        int rect_index = 1;
        int color_index = lua_gettop(L) < 2 ? 0 : 2;

        lua_checkstack(L, 8);

        lua_getfield(L, rect_index, "x");
        int x = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect_index, "y");
        int y = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect_index, "w");
        int w = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect_index, "h");
        int h = (int) lua_tonumber(L, -1);

        Color color = { 255, 255, 255, 255 };
        if (color_index != 0) {
            lua_getfield(L, color_index, "r");
            color.r = (unsigned char) lua_tointeger(L, -1);
            lua_getfield(L, color_index, "g");
            color.g = (unsigned char) lua_tointeger(L, -1);
            lua_getfield(L, color_index, "b");
            color.b = (unsigned char) lua_tointeger(L, -1);
            lua_getfield(L, color_index, "a");
            color.a = (unsigned char) lua_tointeger(L, -1);
        }

        DrawRectangle(x, y, w, h, color);
        return 0;
    }

    static int image(lua_State* L) {
        int color_index = lua_gettop(L) < 3 ? 0 : 3;

        Texture* image = (Texture*) lua_touserdata(L, 1);

        lua_getfield(L, 2, "x");
        lua_Number x = lua_tonumber(L, -1);
        lua_getfield(L, 2, "y");
        lua_Number y = lua_tonumber(L, -1);

        Color color = { 255, 255, 255, 255 };
        if (color_index != 0) {
            lua_getfield(L, color_index, "r");
            color.r = (unsigned char) lua_tointeger(L, -1);
            lua_getfield(L, color_index, "g");
            color.g = (unsigned char) lua_tointeger(L, -1);
            lua_getfield(L, color_index, "b");
            color.b = (unsigned char) lua_tointeger(L, -1);
            lua_getfield(L, color_index, "a");
            color.a = (unsigned char) lua_tointeger(L, -1);
        }

        DrawTexture(*image, x, y, color);
        return 0;
    }

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L,
            std::pair { rect, "rect" },
            std::pair { image, "image" }
        );

        lua_setfield(L, -2, "draw");
    }
}
