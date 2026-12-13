# Dungeon · Milestone 0

This C++17 smoke test draws the same frame on Windows and WebAssembly.
Use **Command Prompt (cmd.exe)** from the project root. Commands below
assume Visual Studio 2019 Build Tools with Desktop development with C++,
MSVC v142, Windows 10 SDK and C++ CMake tools (CMake 3.20 and Ninja).
Install Git and Python 3 on PATH. First setup needs internet access.
CMake downloads Raylib 5.5 and checks its SHA-256 on a clean configure.

## Start each terminal

```bat
cd /d C:\Users\Salma\Documents\Proj
set "CMROOT=C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake"
set "PATH=%CMROOT%\CMake\bin;%CMROOT%\Ninja;%PATH%"
cmake --version
```

## Windows

```bat
cmake -S . -B build/native -G "Visual Studio 16 2019" -A x64
cmake --build build/native --config Release --target dungeon -- /m:1 /nr:false
build\native\Release\dungeon.exe
```

The VS generator locates MSVC even when cl.exe is outside PATH.
Press Escape or close the window to exit.

## Browser

One-time SDK setup (already done in this checkout). The SDK lives under
build, so repeat this if you remove that directory.

```bat
git clone --depth 1 https://github.com/emscripten-core/emsdk.git build/emsdk
python build/emsdk/emsdk.py install 3.1.74
python build/emsdk/emsdk.py activate 3.1.74
```

After the terminal setup above, run

```bat
call build\emsdk\emsdk_env.bat
where emcc em++ emcmake
emcmake cmake -S . -B build/web -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/web
python -m http.server 8765 --bind 127.0.0.1 --directory build/web
```

Open http://127.0.0.1:8765/dungeon.html in a WebGL-enabled browser.
Keep dungeon.html, dungeon.js and dungeon.wasm together in build/web.
Use HTTP so the browser can fetch the Wasm module. Ctrl+C stops the server.
For source edits, repeat just the relevant build command and relaunch or refresh.

This checkout was configured with a shared local copy of the same Raylib archive.
To reuse it in a new build tree, append
`"-DFETCHCONTENT_SOURCE_DIR_RAYLIB=%CD%/build/raylib-5.5"` to either configure
command while that extracted folder exists. Separate build trees keep compiler
and platform settings from leaking between targets.

## Smoke checklist

- [ ] Both targets show an 800 × 600 dark surface with a centered mint square.
- [ ] Dev Build appears at upper left and live FPS at upper right.
- [ ] Windows closes cleanly. Browser refresh works without console errors.

Windows owns the loop and targets 60 FPS. Emscripten registers DrawFrame
with the browser so input and repaint events can run between frames.
Browser FPS can vary with display refresh and tab visibility.

**Small challenge** Change the square size from 80 to 96 and compute its
origin from the surface dimensions. Verify equal opposite margins on both targets.

In Milestone 1, put the grid and generator in plain C++ under src/sim/.
Keep Raylib input, drawing and loop setup in main.cpp so a headless test
can link the same simulation without creating a window.
# game
