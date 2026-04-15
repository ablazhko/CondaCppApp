# CondaCppApp

A simple cross-platform C++ application built with CMake.

## Build Instructions

### Windows

1. Open a Developer Command Prompt or PowerShell.
2. Create a build folder:
   ```powershell
   mkdir build
   cd build
   ```
3. Generate build files with CMake:
   ```powershell
   cmake ..
   ```
4. Build the project:
   ```powershell
   cmake --build . --config Release
   ```

### Linux

1. Open a terminal.
2. Create a build folder:
   ```bash
   mkdir build
   cd build
   ```
3. Generate build files with CMake:
   ```bash
   cmake ..
   ```
4. Build the project:
   ```bash
   cmake --build .
   ```

## Notes

- The executable is named `SystemInfoApp`.
- Sources are located under `src/main.cpp`.
- Use `cmake --build . --config Debug` for a debug build on Windows if needed.
