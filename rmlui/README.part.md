## RmlUi

HTML/CSS user interface with [RmlUi](https://mikke89.github.io/RmlUiDoc/) 6.2
(see `rmlui.cmake`). Needs the FreeType development package:
`mingw-w64-ucrt-x86_64-freetype` (MSYS2) or `libfreetype-dev` (Debian/Ubuntu).

- `src/Ui.cpp` connects RmlUi to raylib (drawing with rlgl, mouse input). It is
  the only file that includes the RmlUi headers; the game uses `src/include/Ui.h`.
- `ResourceManager` calls `ui::init()` and `ui::shutdown()`.
- The menu (`src/States/Menu.cpp`) is an example: `resources/ui/menu.rml` and
  `menu.rcss`. Buttons are connected with `ui::onClick`.
- Fonts are in `resources/fonts/` (Rajdhani, license in `OFL.txt`). To use
  another one, change the `loadFont` calls in `Ui.cpp` and `font-family` in the
  `.rcss` files.
- `ui::update` only forwards the mouse (move, buttons, wheel) to RmlUi; keyboard
  and text input are not connected.
- Files are read through raylib (`LoadFileData`), so documents and fonts also
  work from inside the Android APK. On Android and Web, `rmlui.cmake` downloads
  and compiles FreeType.
- The interface scales with the window height (`applyScale` in `Ui.cpp`), so use
  `dp` units in the `.rcss` files.
