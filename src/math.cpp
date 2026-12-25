#include "color.hpp"

#include "jon.hpp"

namespace jon::math {
    static int lerp(lua_State* L) {
        lua_Number src = lua_tonumber(L, 1);
        lua_Number dst = lua_tonumber(L, 2);
        lua_Number t = lua_tonumber(L, 3);

        lua_pushnumber(L, src * (1 - t) + dst * t);
        return 1;
    }

    static int vec2(lua_State* L) {
        lua_createtable(L, 0, 2);
        lua_insert(L, 1);

        lua_setfield(L, 1, "y");
        lua_setfield(L, 1, "x");

        return 1;
    }

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L,
            std::pair { lerp, "lerp" },
            std::pair { vec2, "vec2" }
        );

        lua_setfield(L, -2, "math");
    }
}
