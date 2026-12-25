#include "window.hpp"

#include <raylib.h>

#include "jon.hpp"

static int init_width = 0;
static int init_height = 0;

namespace jon::window {
    static int init(lua_State* L) {
        int argc = lua_gettop(L);

        if (argc >= 2) {
            init_width = lua_tointeger(L, 1);
            init_height = lua_tointeger(L, 2);
            SetWindowSize(init_width, init_height);

            if (argc == 3) {
                SetWindowTitle(lua_tostring(L, 3));
            }
        } else {
            init_width = GetScreenWidth();
            init_height = GetScreenHeight();
        }

        jon::get_field(L, "window");
        return 1;
    }

    static int get_init_width(lua_State* L) {
        lua_pushinteger(L, init_width);
        return 1;
    }

    static int get_init_height(lua_State* L) {
        lua_pushinteger(L, init_height);
        return 1;
    }

    static int set_init_width(lua_State* L) {
        init_width = lua_tointeger(L, -1);
        jon::get_field(L, "window");
        return 1;
    }

    static int set_init_height(lua_State* L) {
        init_height = lua_tointeger(L, -1);
        jon::get_field(L, "window");
        return 1;
    }

    static int get_width(lua_State* L) {
        lua_pushinteger(L, GetScreenWidth());
        return 1;
    }

    static int get_height(lua_State* L) {
        lua_pushinteger(L, GetScreenHeight());
        return 1;
    }

    static int set_width(lua_State* L) {
        SetWindowSize(lua_tointeger(L, -1), GetScreenHeight());
        jon::get_field(L, "window");
        return 1;
    }

    static int set_height(lua_State* L) {
        SetWindowSize(GetScreenWidth(), lua_tointeger(L, -1));
        jon::get_field(L, "window");
        return 1;
    }

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L,
            std::pair { init, "init" },
            std::pair { get_init_width, "get_init_width" },
            std::pair { get_init_height, "get_init_height" },
            std::pair { set_init_width, "set_init_width" },
            std::pair { set_init_height, "set_init_height" },
            std::pair { get_width, "get_width" },
            std::pair { get_height, "get_height" },
            std::pair { set_width, "set_width" },
            std::pair { set_height, "set_height" }
        );

        lua_setfield(L, -2, "window");
    }
}
