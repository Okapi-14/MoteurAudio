# MoteurG5 AudioInput

## Why launch was failing
This repository ships **prebuilt Windows-only dependencies** (`.lib`/`.dll`) for FMOD and GLFW.
Trying to configure/build on Linux/macOS fails by design.

## Run on Windows (Visual Studio)
1. Install **Visual Studio 2022** with *Desktop development with C++*.
2. Install the **Vulkan SDK** (so `find_package(Vulkan REQUIRED)` can locate Vulkan headers/libs).
3. Open a *x64 Native Tools Command Prompt for VS 2022*.
4. Configure:
   ```bat
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   ```
5. Build:
   ```bat
   cmake --build build --config Debug
   ```
6. Run:
   ```bat
   .\build\Debug\MoteurAudio.exe
   ```

## Notes
- The test sound button now points to `assets/sounds/test.mp3` (the file that exists in this repo).
- `fmod.dll` and `glfw3.dll` are copied automatically next to the executable after build.
