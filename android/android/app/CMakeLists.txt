cmake_minimum_required(VERSION 3.25)
project(game C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

get_filename_component(PROJECT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)

set(PLATFORM "Android" CACHE STRING "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS "${PROJECT_ROOT}/src/*.cpp")

# the name "game" must match android.app.lib_name in AndroidManifest.xml
add_library(game SHARED ${GAME_SOURCES})
target_include_directories(game PRIVATE "${PROJECT_ROOT}/src/include")
target_compile_options(game PRIVATE -Wall -Wextra -Wno-unused-parameter)

include("${PROJECT_ROOT}/raylib.cmake")
target_link_libraries(game PRIVATE log android EGL GLESv2 OpenSLES m)
target_link_options(game PRIVATE -u ANativeActivity_onCreate)

include("${PROJECT_ROOT}/rmlui.cmake" OPTIONAL)
