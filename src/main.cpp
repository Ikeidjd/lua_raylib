#include <iostream>
#include <ctime>

#include <lua.hpp>

#include <raylib.h>

// A simple framework
// jon.load() is called at the start; it may not be defined
// jon.update(delta) is called in a loop; it must be defined

#define JON_TABLE_NAME "jon"
#define JON_LOAD_FUNCTION_NAME "load"
#define JON_UPDATE_FUNCTION_NAME "update"

void jon_get_field(lua_State* L, const char* function_name) {
    lua_getglobal(L, JON_TABLE_NAME);
    lua_getfield(L, -1, function_name);
    lua_remove(L, -2);
}

int jon_pcall(lua_State* L, int nargs = 0, int nresults = 0) {
    return lua_pcall(L, nargs, nresults, 0);
}

void jon_call_ignore_errors(lua_State* L, int nargs = 0, int nresults = 0) {
    if (lua_pcall(L, nargs, nresults, 0) != LUA_OK) {
        lua_pop(L, -1);
    }
}

int main() {
    // Setup
    lua_State* L = lua_newstate(luaL_alloc, NULL, std::time(NULL));
    luaL_openlibs(L);

    // Adding the jon table
    lua_newtable(L);
    lua_setglobal(L, "jon");

    // Loading the file
    if (luaL_loadfile(L, "./lua/main.lua") != LUA_OK) {
        std::cerr << "Could not load file\n";
        return -1;
    }

    // Running the file
    if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
        std::cout << lua_tostring(L, -1);
        return -1;
    }

    InitWindow(600, 600, "GAME");
    SetTargetFPS(60);

    // jon.load() is called at the start
    // If not defined, it just doesn't do anything; errors don't matter
    jon_get_field(L, JON_LOAD_FUNCTION_NAME);
    jon_call_ignore_errors(L);

    // jon.update() is called in a loop
    while (!WindowShouldClose()) {
        jon_get_field(L, JON_UPDATE_FUNCTION_NAME);
        lua_pushnumber(L, GetFrameTime());

        if (jon_pcall(L, 1) != LUA_OK) {
            // std::cout << "Error: could not call " JON_TABLE_NAME "." JON_UPDATE_FUNCTION_NAME "(delta). Make sure to define it.\n";
            std::cout << lua_tostring(L, -1) << "\n";
            return -1;
        }

        BeginDrawing();
        EndDrawing();
    }

    CloseWindow();

    lua_close(L);
    return 0;
}
