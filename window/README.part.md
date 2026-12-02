## Structure

```
src/
├── main.cpp               creates the Window and runs it
├── Window.cpp             InitWindow, main loop, CloseWindow
├── App.cpp                update and draw
└── include/
    ├── config.h           window size, title and flags
    └── Window.h / App.h
CMakeLists.txt              build (picks up every .cpp in src/)
CMakePresets.json           configure/build presets
libs.cmake                  includes the libs below (add yours at the end)
raylib.cmake                raylib 6.2 (downloaded by CMake)
web/                        shell.html and web.cmake (WebAssembly build)
```

## Linux

To link the project you need the X11 and OpenGL development packages
(`libgl-dev`, `libx11-dev`, `libxrandr-dev`, `libxinerama-dev`,
`libxcursor-dev`, `libxi-dev` on Debian/Ubuntu).
