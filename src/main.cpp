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
}

namespace jon::window {
    int init(lua_State* L) {
        int argc = lua_gettop(L);

        int width = argc < 1 ? 600 : lua_tointeger(L, 1);
        int height = argc < 2 ? 600 : lua_tointeger(L, 2);
        const char* title = argc < 3 ? "GAME" : lua_tostring(L, 3);

        InitWindow(width, height, title);
        return 0;
    }
}

namespace jon::rect {
    int new_rect(lua_State* L) {
        lua_createtable(L, 0, 4);
        lua_insert(L, 1);

        lua_setfield(L, 1, "h");
        lua_setfield(L, 1, "w");
        lua_setfield(L, 1, "y");
        lua_setfield(L, 1, "x");

        return 1;
    }
}

namespace jon::color {
    int new_color(lua_State* L) {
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
}

namespace jon::graphics {
    int rect(lua_State* L) {
        constexpr int rect = 1;
        constexpr int color = 2;

        lua_checkstack(L, 8);

        lua_getfield(L, rect, "x");
        int x = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect, "y");
        int y = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect, "w");
        int w = (int) lua_tonumber(L, -1);
        lua_getfield(L, rect, "h");
        int h = (int) lua_tonumber(L, -1);

        lua_getfield(L, color, "r");
        unsigned char r = (unsigned char) lua_tointeger(L, -1);
        lua_getfield(L, color, "g");
        unsigned char g = (unsigned char) lua_tointeger(L, -1);
        lua_getfield(L, color, "b");
        unsigned char b = (unsigned char) lua_tointeger(L, -1);
        lua_getfield(L, color, "a");
        unsigned char a = (unsigned char) lua_tointeger(L, -1);

        DrawRectangle(x, y, w, h, Color { r, g, b, a });
        return 0;
    }
}

int main() {
    // Setup
    lua_State* L = lua_newstate(luaL_alloc, NULL, std::time(NULL));
    luaL_openlibs(L);

    // Adding the jon table
    lua_newtable(L);
    lua_setglobal(L, "jon");
    lua_getglobal(L, "jon");

    // Adding the Rect table
    lua_newtable(L);

    lua_pushcfunction(L, jon::rect::new_rect);
    lua_setfield(L, -2, "new");

    lua_setfield(L, -2, "Rect");

    // Adding the Color table
    lua_newtable(L);

    lua_pushcfunction(L, jon::color::new_color);
    lua_setfield(L, -2, "new");

    lua_setfield(L, -2, "Color");

    // Adding the graphics table
    lua_newtable(L);

    lua_pushcfunction(L, jon::graphics::rect);
    lua_setfield(L, -2, "rect");

    lua_setfield(L, -2, "graphics");

    // Adding the window table
    lua_newtable(L);

    lua_pushcfunction(L, jon::window::init);
    lua_setfield(L, -2, "init");

    lua_setfield(L, -2, "window");

    // Popping the jon table
    lua_pop(L, 1);

    // Loading the file
    if (luaL_loadfile(L, "./teal/main.lua") != LUA_OK) {
        std::cerr << "Could not load file\n";
        return -1;
    }

    // Running the file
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
