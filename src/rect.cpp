#include "rect.hpp"

#include "jon.hpp"

namespace jon::rect {
    static int new_rect(lua_State* L) {
        lua_createtable(L, 0, 4);
        lua_insert(L, 1);

        lua_setfield(L, 1, "h");
        lua_setfield(L, 1, "w");
        lua_setfield(L, 1, "y");
        lua_setfield(L, 1, "x");

        return 1;
    }

    void add_table(lua_State* L) {
        lua_newtable(L);

        add_functions_to_table(L, std::pair { new_rect, "new" });

        lua_setfield(L, -2, "Rect");
    }
}
