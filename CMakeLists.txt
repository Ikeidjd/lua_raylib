cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_FLAGS "-Wall -Wextra -Wpedantic -Werror -fno-strict-aliasing -O0 -ggdb")

project(lua_test VERSION 1.0)

file(GLOB_RECURSE SRC_FILES src/*.cpp)
add_executable(lua_test ${SRC_FILES})

target_link_directories(lua_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/lua/lib)
target_link_directories(lua_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib/lib)
target_link_libraries(lua_test PRIVATE lua raylib winmm)

target_include_directories(lua_test PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(lua_test PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/lua/include)
target_include_directories(lua_test PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib/include)
