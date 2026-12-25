#include "window.hpp"

#include <raylib.h>

#include "jon.hpp"

namespace jon::window {
    static int init(lua_State* L) {
        int argc = lua_gettop(L);

        if (argc >= 2) {
            int width = lua_tointeger(L, 1);
            int height = lua_tointeger(L, 2);
            SetWindowSize(width, height);

            if (argc == 3) {
                SetWindowTitle(lua_tostring(L, 3));
            }
        }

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
