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
        Texture* image = (Texture*) lua_touserdata(L, 1);

        lua_getfield(L, 2, "x");
        float x = lua_tonumber(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 2, "y");
        float y = lua_tonumber(L, -1);
        lua_pop(L, 1);

        float scale_x = 1.0f;
        float scale_y = 1.0f;
        if (lua_gettop(L) >= 3) {
            lua_getfield(L, 3, "x");
            scale_x = lua_tonumber(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, 3, "y");
            scale_y = lua_tonumber(L, -1);
            lua_pop(L, 1);
        }

        float rotation = lua_gettop(L) < 4 ? 0.0 : lua_tonumber(L, 4);

        int color_index = 5;
        Color color = { 255, 255, 255, 255 };
        if (lua_gettop(L) == color_index) {
            lua_getfield(L, color_index, "r");
            color.r = (unsigned char) lua_tointeger(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, color_index, "g");
            color.g = (unsigned char) lua_tointeger(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, color_index, "b");
            color.b = (unsigned char) lua_tointeger(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, color_index, "a");
            color.a = (unsigned char) lua_tointeger(L, -1);
            lua_pop(L, 1);
        }

        Rectangle src = {
            .x = 0,
            .y = 0,
            .width = (float) image->width,
            .height = (float) image->height,
        };

        Rectangle dst = {
            .x = (float) x * scale_x,
            .y = (float) y * scale_y,
            .width = (float) image->width * scale_x,
            .height = (float) image->height * scale_y,
        };

        DrawTexturePro(*image, src, dst, { (float) image->width, (float) image->height }, rotation, color);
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
