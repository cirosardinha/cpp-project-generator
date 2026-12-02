# __PROJECT__

Base template for C++20 games with [raylib](https://www.raylib.com/), clang + CMake + Ninja (Windows MSYS2 ucrt64 or Linux). It can also be built for the web and, if chosen in the setup, for Android.

## Structure

```
src/
├── main.cpp               creates the Window and runs it
├── Window.cpp             InitWindow, main loop, CloseWindow
├── Game.cpp               state table, constructor, update/draw
├── Input.cpp              handleInput: global keys, every frame
├── States/                one file per state (Menu, Gameplay, GameOver)
├── ResourceManager.cpp    textures, sounds, music
└── include/
    ├── config.h
    └── Window.h / Game.h / States.h / Input.h / ResourceManager.h
CMakeLists.txt              build (picks up every .cpp in src/)
CMakePresets.json           configure/build presets
libs.cmake                  includes the libs below (add yours at the end)
raylib.cmake                raylib 6.2 (downloaded by CMake)
web/                        shell.html and web.cmake (WebAssembly build)
resources/                  images / sfx / musics
```

If you chose them in the setup, there are also `rmlui.cmake` (and `src/Ui.cpp`),
`android.cmake` and the `android/` folder, described in the sections below.

## Build

Presets are prefixed with the system name (`windows-debug`, `windows-release`,
`linux-debug`, `linux-release`). Examples with `linux-debug`:

```
cmake --preset linux-debug                          configure (once)
cmake --build --preset linux-debug                  build
cmake --build --preset linux-debug --target run     run
cmake --build --preset linux-debug --target clean   clean
cmake --build --preset linux-debug --clean-first    clean and build
```

The executable is at `build/<preset>/<project-name>` (with `.exe` on Windows; the
web build produces `build/web-release/<project-name>.html`). F5 in VS Code builds in
debug and opens gdb. Requires `clang`, `ninja` and `cmake` in the PATH (MSYS2
ucrt64 on Windows). The first configure needs internet and takes longer,
because it compiles raylib.

## Linux

To link the game you need the X11 and OpenGL development packages (`libgl-dev`,
`libx11-dev`, `libxrandr-dev`, `libxinerama-dev`, `libxcursor-dev`,
`libxi-dev` on Debian/Ubuntu).

## raylib version

raylib 6.2 is downloaded by `raylib.cmake`. To update, change the URL there. When
you run a game, the first log line shows the lib version
(`INFO: Initializing raylib 6.2`).

## States

`Game.h` defines the `enum GameState` and `Game.cpp` the `stateTable`, which
maps each state to an `{update, draw}` pair. Each state lives in `src/States/`.
New state:

1. add it to the enum, before `STATE_COUNT`
2. create `src/States/X.cpp` with `updateX`/`drawX` and declare both in `States.h`
3. add the line `StateFunctions{ updateX, drawX }` to the `stateTable`,
   in the same order as the enum (the `static_assert` warns if one is missing)

`.cpp` files in any subfolder of `src/` are picked up by the build automatically
(`.h` files go in `src/include/`).

## Input

`handleInput(Game& game)`, in `src/Input.cpp`, runs every frame at the start of
`Game::update`, before the state's update. It is for keys that apply on any
screen (fullscreen, pause, debug); the commented example turns on fullscreen
with F11. Input specific to one state stays in its `update`, like ENTER or a
click in `Menu.cpp` and ESC in `Gameplay.cpp`.

## Resources

Texture/sound/music fields live in `ResourceManager`, loaded in `load()` and
unloaded in `unload()`.

Sound and music also require uncommenting `InitAudioDevice()` and
`CloseAudioDevice()` in `Window`.
