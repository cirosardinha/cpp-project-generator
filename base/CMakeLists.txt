cmake_minimum_required(VERSION 3.22)
project(__PROJECT__ C CXX)

if(POLICY CMP0135)
	cmake_policy(SET CMP0135 NEW)
endif()

if(EMSCRIPTEN)
	set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE src/include)

target_compile_options(${PROJECT_NAME} PRIVATE
	-Wall -Wextra -pedantic-errors -Wno-unused-parameter -Wno-missing-braces
	-Wno-missing-field-initializers)

if(WIN32)
	target_link_options(${PROJECT_NAME} PRIVATE -static)
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT EMSCRIPTEN)
	target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=address,undefined)
	target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address,undefined)
endif()

if(EMSCRIPTEN)
	set(RUN_COMMAND emrun $<TARGET_FILE:${PROJECT_NAME}>)
else()
	set(RUN_COMMAND $<TARGET_FILE:${PROJECT_NAME}>)
endif()

add_custom_target(run
	COMMAND ${RUN_COMMAND}
	DEPENDS ${PROJECT_NAME}
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	USES_TERMINAL)

if(MINGW)
	get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
	get_filename_component(MINGW_PREFIX "${MINGW_BIN}" DIRECTORY)
	list(APPEND CMAKE_PREFIX_PATH "${MINGW_PREFIX}")
endif()

include(libs.cmake OPTIONAL)
