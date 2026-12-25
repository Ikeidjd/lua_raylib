#include "types.hpp"

#include <raylib.h>

#include "jon.hpp"

namespace jon::types {
    static int new_vec2(lua_State* L) {
        lua_createtable(L, 0, 2);
        lua_insert(L, 1);

        lua_setfield(L, 1, "y");
        lua_setfield(L, 1, "x");

        return 1;
    }

    static int new_rect(lua_State* L) {
        lua_createtable(L, 0, 4);
        lua_insert(L, 1);

        lua_setfield(L, 1, "h");
        lua_setfield(L, 1, "w");
        lua_setfield(L, 1, "y");
        lua_setfield(L, 1, "x");

        return 1;
    }

    static int new_color(lua_State* L) {
        lua_createtable(L, 0, 4);
        lua_insert(L, 1);

        // If no alpha value is given
        if (lua_gettop(L) < 5) {
            lua_pushinteger(L, 255);
        }

        lua_setfield(L, 1, "a");
        lua_setfield(L, 1, "b");
        lua_setfield(L, 1, "g");
        lua_setfield(L, 1, "r");

        return 1;
    }

    static int new_image(lua_State* L) {
        const char* file_path = lua_tostring(L, 1);

        // TODO: fix memory leak maybe
        Texture* image = (Texture*) lua_newuserdata(L, sizeof(*image));
        *image = LoadTexture(file_path);

        luaL_getmetatable(L, "jon.Image");
        lua_setmetatable(L, -2);
        return 1;
    }

    static int image_get_width(lua_State* L) {
        Image* image = (Image*) lua_touserdata(L, 1);
        lua_pushinteger(L, image->width);
        return 1;
    }

    static int image_get_height(lua_State* L) {
        Image* image = (Image*) lua_touserdata(L, 1);
        lua_pushinteger(L, image->height);
        return 1;
    }

    void add_table(lua_State* L) {
        luaL_newmetatable(L, "jon.Image");
        luaL_getmetatable(L, "jon.Image");
        lua_setfield(L, -2, "__index");

        add_functions_to_table(L,
            std::pair { image_get_width, "get_width" },
            std::pair { image_get_height, "get_height" }
        );

        lua_pop(L, 1);

        lua_newtable(L);

        add_functions_to_table(L,
            std::pair { new_vec2, "new_vec2" },
            std::pair { new_rect, "new_rect" },
            std::pair { new_color, "new_color" },
            std::pair { new_image, "new_image" }
        );

        lua_setfield(L, -2, "types");
    }
}
