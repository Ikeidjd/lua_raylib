#include "window.hpp"

#include <raylib.h>

#include "jon.hpp"

namespace jon::window {
    static int init(lua_State* L) {
        int argc = lua_gettop(L);

        int width = argc < 1 ? 600 : lua_tointeger(L, 1);
        int height = argc < 2 ? 600 : lua_tointeger(L, 2);
        const char* title = argc < 3 ? "GAME" : lua_tostring(L, 3);

        InitWindow(width, height, title);
        return 0;
    }

    static int get_width(lua_State* L) {
        lua_pushinteger(L, GetScreenWidth());
        return 1;
    }

    static int get_height(lua_State* L) {
        lua_pushinteger(L, GetScreenHeight());
        return 1;
    }

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L,
            std::pair { init, "init" },
            std::pair { get_width, "get_width" },
            std::pair { get_height, "get_height" }
        );

        lua_setfield(L, -2, "window");
    }
}
