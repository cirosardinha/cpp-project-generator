if(ANDROID OR EMSCRIPTEN)
	foreach(option ZLIB BZIP2 PNG HARFBUZZ BROTLI)
		set(FT_DISABLE_${option} ON CACHE BOOL "" FORCE)
	endforeach()
	FetchContent_Declare(
		freetype
		URL https://github.com/freetype/freetype/archive/refs/tags/VER-2-13-3.tar.gz
		OVERRIDE_FIND_PACKAGE)
	# FreeType asks for CMake < 3.10 (deprecation warning)
	set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
	FetchContent_MakeAvailable(freetype)
	unset(CMAKE_POLICY_VERSION_MINIMUM)
	if(NOT TARGET Freetype::Freetype)
		add_library(Freetype::Freetype ALIAS freetype)
	endif()
else()
	find_package(Freetype REQUIRED)
endif()

FetchContent_Declare(
	rmlui
	URL https://github.com/mikke89/RmlUi/archive/refs/tags/6.2.tar.gz)
set(RMLUI_SAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(rmlui)

target_link_libraries(${PROJECT_NAME} PRIVATE RmlUi::RmlUi)
# the strict warnings of the project do not apply to the RmlUi headers
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE
	$<TARGET_PROPERTY:RmlUi::Core,INTERFACE_INCLUDE_DIRECTORIES>)
