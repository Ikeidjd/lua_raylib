#include "color.hpp"

#include "jon.hpp"

namespace jon::color {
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

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L, std::pair { new_color, "new" });

        lua_setfield(L, -2, "Color");
    }
}
