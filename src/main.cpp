#include <iostream>
#include <ctime>

#include <lua.hpp>

#include <raylib.h>

#include "jon.hpp"

// A simple framework
// jon.on_load() is called at the start; it may not be defined
// jon.on_update(delta) is called in a loop; it must be defined
// jon.on_draw() is called in a loop; it must be defined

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
