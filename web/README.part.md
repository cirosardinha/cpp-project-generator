## Web

Builds a page with WebAssembly using the
[Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).
It does not use the compilers of the other presets, only `cmake` and `ninja`.

Install the SDK once:

```
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
emsdk install latest
emsdk activate latest
```

In each new terminal, before the commands below, make Emscripten visible. The
presets read the `EMSDK` variable to find the toolchain, and the `run` target
uses `emrun`, which has to be in the PATH.

PowerShell (change the path to where you cloned `emsdk`):

```
$env:EMSDK = "C:\Users\you\emsdk"
$env:Path = "$env:EMSDK;$env:EMSDK\upstream\emscripten;" + $env:Path
```

Linux and macOS:

```
source ~/emsdk/emsdk_env.sh
```

Then:

```
cmake --preset web-release
cmake --build --preset web-release
cmake --build --preset web-release --target run
```

The last command starts a local server with `emrun` and opens the browser; it
keeps running until you press Ctrl+C. If it says that `emrun` is not
recognized, the lines above were not applied in this terminal.

The result is in `build/web-release/`: the `.html`, `.js` and `.wasm` files, and
the `.data` file (the packed `resources/` folder) if the project has one. To
publish, serve them over HTTP.

The page is `web/shell.html`: change the title and the styles there. The loop is
the same as on desktop: the `-sASYNCIFY` flag, in `web/web.cmake`, lets the
browser keep running while it loops.
