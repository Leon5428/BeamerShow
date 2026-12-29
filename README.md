# BeamerShow

A lightweight, cross-platform presenter for LaTeX Beamer PDFs, built with C++17 and wxWidgets for Windows, Linux, and macOS.

## Current version

The first application shell starts directly in window A. Its compact top bar contains the File, Presentation, Navigation, Startup Settings, and Help entries, alongside the custom window controls. They map respectively to `beamershow/features/file`, `beamershow/features/presentation`, `beamershow/features/navigation`, `beamershow/features/startup_settings`, and `beamershow/features/help`.

## Build

Requirements:

- CMake 3.20 or newer
- A C++17 compiler
- A static wxWidgets installation with the `core` and `base` components

Configure and build with CMake:

```sh
cmake -S . -B build
cmake --build build --config Release
```

CMake must be able to find the static wxWidgets installation. With MSYS2 UCRT64 on Windows, pass its CMake package directory when needed:

```sh
cmake -S . -B build -DwxWidgets_DIR="C:/msys64/ucrt64/lib/cmake/wxWidgets-3.4"
```

For other installations, set `wxWidgets_DIR` to the matching static wxWidgets CMake package directory, or make the static `wx-config` available on `PATH`.

wxWidgets and the MinGW runtime libraries are linked statically. Native Windows system libraries remain platform-provided dependencies.
