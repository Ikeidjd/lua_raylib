#include <iostream>
#include <ctime>

#include <lua.hpp>

#include <raylib.h>

#include "window.hpp"
#include "rect.hpp"
#include "color.hpp"
#include "graphics.hpp"

// A simple framework
// jon.load() is called at the start; it may not be defined
// jon.update(delta) is called in a loop; it must be defined

#define JON_TABLE_NAME "jon"
#define JON_LOAD_FUNCTION_NAME "load"
#define JON_UPDATE_FUNCTION_NAME "update"
#define JON_DRAW_FUNCTION_NAME "draw"

namespace jon {
    int get_field(lua_State* L, const char* function_name) {
        lua_getglobal(L, JON_TABLE_NAME);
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
        jon::rect::add_table(L);
        jon::color::add_table(L);
        jon::graphics::add_table(L);

        // Popping the jon table
        lua_pop(L, 1);
    }
}

int main() {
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

    SetTraceLogLevel(LOG_ERROR);
    SetTargetFPS(60);

    // jon.load() is called at the start
    // If it's not defined, it just doesn't do anything
    if (jon::get_field(L, JON_LOAD_FUNCTION_NAME) == LUA_TNIL) {
        lua_pop(L, 1);
    } else if (jon::pcall(L) != LUA_OK) {
        std::cout << "Error when calling jon.load(): " << lua_tostring(L, -1) << "\n";
        return -1;
    }

    // jon.update() is called in a loop
    while (!WindowShouldClose()) {
        jon::get_field(L, JON_UPDATE_FUNCTION_NAME);
        lua_pushnumber(L, GetFrameTime());

        if (jon::pcall(L, 1) != LUA_OK) {
            std::cout << "Error when calling jon.update(delta): " << lua_tostring(L, -1) << "\n";
            return -1;
        }

        BeginDrawing();
        ClearBackground(Color { 0, 0, 0, 255 });

        jon::get_field(L, JON_DRAW_FUNCTION_NAME);

        if (jon::pcall(L) != LUA_OK) {
            std::cout << "Error when calling jon.draw(): " << lua_tostring(L, -1) << "\n";
            return -1;
        }

        EndDrawing();
    }

    CloseWindow();

    lua_close(L);
    return 0;
}
