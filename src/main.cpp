#include <iostream>
#include <ctime>

#include <lua.hpp>

#include <raylib.h>

#include "window.hpp"
#include "types.hpp"
#include "draw.hpp"
#include "math.hpp"
#include "keyboard.hpp"

// A simple framework
// jon.on_load() is called at the start; it may not be defined
// jon.on_update(delta) is called in a loop; it must be defined
// jon.on_draw() is called in a loop; it must be defined

namespace jon {
    int get_field(lua_State* L, const char* function_name) {
        lua_getglobal(L, "jon");
        int type = lua_getfield(L, -1, function_name);
        lua_remove(L, -2);
        return type;
    }

    int pcall(lua_State* L, int nargs = 0, int nresults = 0) {
        return lua_pcall(L, nargs, nresults, 0);
    }

    void add_table(lua_State* L) {
        // Adding the jon table
        lua_newtable(L);
        lua_setglobal(L, "jon");
        lua_getglobal(L, "jon");

        // Adding the subtables
        // This requires the jon table to be at the top of the lua stack
        jon::window::add_table(L);
        jon::types::add_table(L);
        jon::draw::add_table(L);
        jon::math::add_table(L);
        jon::keyboard::add_table(L);

        // Popping the jon table
        lua_pop(L, 1);
    }
}

int main() {
    SetTraceLogLevel(LOG_ERROR);
    SetTargetFPS(60);
    InitWindow(600, 600, "GAME");

    lua_State* L = lua_newstate(luaL_alloc, NULL, std::time(NULL));
    luaL_openlibs(L);

    jon::add_table(L);

    if (luaL_loadfile(L, "./teal/main.lua") != LUA_OK) {
        std::cerr << "Could not load file\n";
        return -1;
    }

    if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
        std::cout << lua_tostring(L, -1);
        return -1;
    }

    // jon.on_load() is called at the start
    // If it's not defined, it just doesn't do anything
    if (jon::get_field(L, "on_load") == LUA_TNIL) {
        lua_pop(L, 1);
    } else if (jon::pcall(L) != LUA_OK) {
        std::cout << "Error when calling jon.on_load(): " << lua_tostring(L, -1) << "\n";
        return -1;
    }

    // jon.on_update() is called in a loop
    while (!WindowShouldClose()) {
        jon::get_field(L, "on_update");
        lua_pushnumber(L, GetFrameTime());

        if (jon::pcall(L, 1) != LUA_OK) {
            std::cout << "Error when calling jon.on_update(delta): " << lua_tostring(L, -1) << "\n";
            return -1;
        }

        BeginDrawing();
        ClearBackground(Color { 0, 0, 0, 255 });

        jon::get_field(L, "on_draw");

        if (jon::pcall(L) != LUA_OK) {
            std::cout << "Error when calling jon.on_draw(): " << lua_tostring(L, -1) << "\n";
            return -1;
        }

        EndDrawing();
    }

    CloseWindow();

    lua_close(L);
    return 0;
}
