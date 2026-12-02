# cpp-project-generator

C++20 project generator with **clang**, **CMake** and **Ninja**. Run `python setup.py` inside this folder (or
`python cpp-project-generator/setup.py` from anywhere): the new project is created in
the current folder, or next to this folder if you run it from inside it.

## Types

| Type | Build | What you get |
| --- | --- | --- |
| simple | CMake | `main.cpp` with a "Hello, world!" |
| window (raylib) | CMake | raylib 6.2 downloaded by CMake, `Window`, `App`, `config.h` |
| game (raylib) | CMake | raylib 6.2 downloaded by CMake, game template (states, `ResourceManager`, `resources/`) and optional RmlUi and `android/` |

The new project's `.vscode` keeps only the configuration for the system where
the setup ran. The setup also checks that the tools are in the PATH, generates a
`README.md` with the commands inside the new project, and asks whether to run
the first configure and whether to run `git init` with a first commit.

For the `game` type, the setup asks `Include RmlUi (HTML/CSS user interface)?`.
If you answer `y`, it adds RmlUi 6.2 (needs the FreeType development package:
`mingw-w64-ucrt-x86_64-freetype` on MSYS2, `libfreetype-dev` on Debian/Ubuntu),
a `Ui.cpp` that connects it to raylib, and a menu example with the Rajdhani
font. The setup also asks `Include Android (Gradle + CMake)?` (independent of the
RmlUi answer). If you answer `y`, the `android/` layer (the `android/` project and `android.cmake`) is
copied, and the README and `.gitignore` get the Android parts.

The `window` and `game` types also have the `web-debug` and `web-release`
presets (WebAssembly, needs the Emscripten SDK). The `simple` type does not.

For the `window` type, the setup asks `Include Dear ImGui?`. If you answer `y`,
it adds ImGui (v1.92.7) and rlImGui, and `App` gets an example panel showing
the FPS.

## Prerequisites

- **Windows (MSYS2 ucrt64):** `pacman -S mingw-w64-ucrt-x86_64-clang mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-gdb`
  and `C:\msys64\ucrt64\bin` in the PATH.
- **Linux:** `clang`, `ninja`, `cmake`, `gdb`. For the window and game types,
  also the X11 and OpenGL development packages (`libgl-dev`, `libx11-dev`,
  `libxrandr-dev`, `libxinerama-dev`, `libxcursor-dev`, `libxi-dev`).
- Python 3.
- Web (window and game types, optional): the Emscripten SDK; the setup puts
  the steps in the README of the new project.
- The first configure of the raylib types needs internet and takes longer,
  because it compiles raylib (and ImGui, if chosen).

## Commands

Presets are prefixed with the system name: `windows-debug`, `windows-release`,
`linux-debug` and `linux-release`. The `linux-*` presets apply to every system
that is not Windows, macOS included.

```
cmake --preset linux-debug                          configure (once)
cmake --build --preset linux-debug                  build
cmake --build --preset linux-debug --target run     run
cmake --build --preset linux-debug --target clean   clean
cmake --build --preset linux-debug --clean-first    clean and build
```

The executable is at `build/<preset>/<project-name>` (with `.exe` on Windows; the
web build produces `build/web-release/<project-name>.html`). F5 in VS Code builds in
debug and opens gdb. Sanitizers (address, undefined) only in the Linux debug
build.

## Adding a lib (CMake)

In the project's `libs.cmake` (in the simple type, create the file; in the others
it already includes raylib and the optional parts, so add yours at the end),
three steps: declare, make available and link.

```cmake
include(FetchContent)

FetchContent_Declare(
	json
	URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)
target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)
```

Then run `cmake --preset ...` again to download the lib.

## Heavy libs: pacman + find_package

`FetchContent` downloads the lib and compiles it together with the project. It
works well for simple libs without dependencies (nlohmann/json, fmt). Libs with
large dependencies (curl, OpenSSL, SDL) are hard to compile from scratch on
Windows. `cpr`, for example, pulls in curl, which needs `meson` to compile
`libpsl`.

For those, use the MSYS2 package and `find_package`:

```
pacman -S mingw-w64-ucrt-x86_64-cpr
```

```cmake
find_package(cpr REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE cpr::cpr)
```

The base `CMakeLists.txt` already adds the MSYS2 folder to `CMAKE_PREFIX_PATH`
(computed from the compiler, only when it is MinGW). Without it, a CMake
installed outside MSYS2 would not find the packages. If you prefer to keep
`FetchContent` for `cpr`, `set(CPR_CURL_USE_LIBPSL OFF)` avoids `meson` (tested
only on Linux).

## Environment assumptions

- Windows: MSYS2 ucrt64 at `C:\msys64` (clang, ninja, gdb). The `.vscode` uses
  the paths `C:/msys64/ucrt64/bin/clang++.exe` and `gdb.exe`.
- The compiler (`clang`/`clang++`) and the generator (`Ninja`) are set in the
  presets (`CMakePresets.json`). To use GCC instead, change `CMAKE_C_COMPILER`
  and `CMAKE_CXX_COMPILER` there and the generator of each preset, and use
  `g++` in `c_cpp_properties.json`.
- The `-static` and the warning options in `CMakeLists.txt` work for both GCC
  and clang.
- Recent clang may warn about things GCC does not. A known example is
  `-Wtautological-compare` in raylib's `stb_vorbis.c`, which is harmless.
- Changing the generator in an already configured `build` folder fails: delete
  the folder.

## Repository structure

```
setup.py     the generator
check.py     generates every combination and checks it (see the end of this file)
base/        CMakeLists.txt, CMakePresets.json, .clang-format, .vscode, src/main.cpp, src/include/
raylib/      copied on top of the base in the window and game types: libs.cmake,
             raylib.cmake
window/      copied on top of the base: Window, App, config.h, README.part.md
web/         web-presets.json, shell.html and web.cmake, added to the window and game
             types (the project gets web/shell.html and web/web.cmake)
imgui/       optional, copied last: imgui.cmake, App with ImGui
game/        copied on top of the base: game template (States, resources/)
android/     optional for the game type, copied last: android/ (Gradle + CMake project), android.cmake
rmlui/       optional for the game type, copied last: rmlui.cmake, Ui.cpp (RmlUi + raylib), example menu, Rajdhani font
```

## Versions

What is pinned and where. When you change one, change it here too.

| What | Version | Where |
|---|---|---|
| C++ standard | 20 | `base/CMakeLists.txt` |
| CMake (minimum) | 3.22 (Android: 3.25) | `base/CMakeLists.txt`, `android/android/app/CMakeLists.txt` |
| raylib | 6.2 | `raylib/raylib.cmake` |
| Dear ImGui | 1.92.7 | `imgui/imgui.cmake` |
| rlImGui | tag `Raylib_6_0`, used with raylib 6.2 | `imgui/imgui.cmake` |
| RmlUi | 6.2 | `rmlui/rmlui.cmake` |
| FreeType | 2.13.3 (Android and Web only) | `rmlui/rmlui.cmake` |
| Android Gradle Plugin | 9.4.1 | `android/android/build.gradle` |
| Gradle | 9.6.0 | `android/android/gradle/wrapper/gradle-wrapper.properties` |
| CMake used by the Android build | 4.1.2 | `android/android/app/build.gradle` |
| NDK | 27.0.12077973 | `android/android/app/build.gradle` |
| Android SDK | compile and target 34, minimum 29 | `android/android/app/build.gradle` |

## Checking the generator

`python check.py` generates every combination (simple, window, window with
ImGui, game, game with RmlUi only, game with Android only, game with RmlUi and
Android) in a temporary folder and checks the
files, the placeholders and the presets. It does not compile anything. Run it
after changing the generator or any of the layers.
