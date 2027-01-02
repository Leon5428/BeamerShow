# BeamerShow

**A lightweight, cross-platform presentation assistant for LaTeX Beamer PDFs**

[简体中文](README.md) | English

BeamerShow is built with C++17 and wxWidgets and supports Windows, Linux, and macOS. It is designed for presenting slides created with LaTeX Beamer, aiming to provide a native, clear two-window presentation experience while staying lightweight and resource-friendly.

## Project Origin

The second time I taught an open-source course to first-year students, I was presenting a LaTeX Beamer PDF on the large screen in the lecture hall using Edge and viewing my Markdown notes in Typora on my own computer. Before class, I thought this setup would be fine. As I taught, however, I realized that advancing the slides and scrolling through my notes required switching back and forth between two windows, with my mouse moving between the two screens. The flow of the lecture was constantly interrupted, and that class did not go as well as I had hoped.

After class, I tried several Beamer PDF presentation tools. They were all excellent, but I never found one that fully met my needs, so I decided to build my own: a lightweight tool that would be more convenient to use. That tool is BeamerShow.

## Design Goals

BeamerShow separates presenting into two windows:

- **Window A (presenter view)**: The main application window and the only window shown at startup. A is modular: its top bar provides five entries — 文件 (File), 演示 (Presentation), 导航 (Navigation), 启动设置 (Startup Settings), and 帮助 (Help) — corresponding to the `file`, `presentation`, `navigation`, `startup_settings`, and `help` modules under `beamershow/features/`. Each module's interface is displayed in A's main workspace.
- **Window B (presentation window)**: The slideshow window for the presentation file. It opens only after a file is selected and presentation begins. It uses a simple standard system window appearance with minimize, restore, and close buttons.

Key characteristics:

- **Lightweight and native**: Built on C++17 and wxWidgets, with wxWidgets linked statically to keep runtime dependencies and resource usage low.
- **Cross-platform**: One codebase targets Windows, Linux, and macOS, with platform-specific integration for each platform's window capabilities.
- **Modular**: The main window handles only navigation and hosting module interfaces. Each feature lives in its own directory under `beamershow/features/`, keeping the code easy to extend and maintain.

## Current Status

The current version is 0.1.0 (in development). Both window shells are implemented, but file selection and presentation are not yet connected.

| Area | Status | Details |
| --- | --- | --- |
| Window A shell and top bar | Implemented | Window A opens at startup. A borderless window with a custom compact top bar containing five navigation entries and custom minimize, maximize/restore, and close buttons |
| Window behavior and platform integration | Implemented | Window dragging and edge resizing are supported. Linux uses native GTK3 drag and resize; macOS enables native minimize |
| Initial window size | Implemented | On first open, the window is centered and sized to the golden ratio (about 61.8%) of the current display's logical width and height. The minimum size is 800×520 (DIP) |
| Feature modules | Directories only | The five module directories exist, but the navigation entries are not wired to interactions yet and the main workspace is currently blank |
| Window B | Standalone first-page preview on Windows x64 | Uses native window controls. An optional development tool displays the first page with PDFium, independently of window A |

The main application still opens only window A. You cannot yet open files or start a presentation from A.

## Tech Stack

| Category | Choice |
| --- | --- |
| Language | C++17 |
| GUI | wxWidgets (`core`, `base`, statically linked) |
| Build system | CMake 3.20+ |
| Platform integration | Win32 / GTK3 / Cocoa (Objective-C++) |
| Supported platforms | Windows, Linux, macOS |
| License | MIT |

## Build and Run

### Requirements

- CMake 3.20 or newer
- A C++17-capable compiler
- A static wxWidgets installation with the `core` and `base` components
- Linux: GTK3 development files (CMake locates `gtk+-3.0` through `pkg-config`)
- macOS: a toolchain with Objective-C++ support (such as Xcode Command Line Tools)

### Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

`CMAKE_BUILD_TYPE=Release` applies to single-configuration generators (Makefiles, Ninja, etc.); with multi-configuration generators, `--config Release` selects the configuration.

CMake must be able to find the static wxWidgets installation. With the MSYS2 UCRT64 toolchain on Windows, point `wxWidgets_DIR` to its CMake package directory:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DwxWidgets_DIR="C:/msys64/ucrt64/lib/cmake/wxWidgets-3.4"
cmake --build build --config Release
```

For other installations, set `wxWidgets_DIR` to the CMake package directory of the matching static wxWidgets build, or make the static `wx-config` available on `PATH`.

wxWidgets and the MinGW runtime libraries are linked statically; native Windows system libraries remain platform-provided dependencies.

### Run

After building, launch the generated executable to open window A:

- Windows: `BeamerShow.exe`
- Linux: `BeamerShow`
- macOS: `BeamerShow.app`

With multi-configuration generators, the executable is placed in the corresponding configuration subdirectory (for example, `build/Release/`). Currently the application only shows the shell of window A.

### Window B first-page preview (Windows x64 only, for development)

The preview is off by default. The main application does not depend on PDFium. Enable the tool in a build directory already configured for wxWidgets:

```powershell
cmake -S . -B build -DBEAMERSHOW_BUILD_PDF_PREVIEW=ON
cmake --build build --config Release --target BPreview
.\build\BPreview.exe "D:\Slides\Example.pdf"
```

For multi-configuration generators, use `build\Release\BPreview.exe`. You can also drop one PDF onto the executable. The tool shows only the first page, initially within 960×720 pixels. As you resize the window, the page stays centered and scales proportionally, with black margins filling any remaining space. Once resizing stops, PDFium renders the page at the new pixel dimensions. Page navigation and password entry are not supported.

On first use, CMake downloads and verifies `pdfium-win-x64.tgz` (without V8) from [PDFium chromium/8244](https://github.com/bblanchon/pdfium-binaries/releases/tag/chromium/8244). For offline configuration, add `-DBEAMERSHOW_PDFIUM_ARCHIVE="D:/deps/pdfium-win-x64.tgz"` to use a local copy of the same archive. When distributing the preview, keep `pdfium.dll`, `PDFium-LICENSE.txt` and `licenses/` alongside it.

## Repository Layout

```text
BeamerShow/
├── beamershow/
│   ├── startup/              Program entry point and app initialization
│   ├── windows/              Main window A with its custom top bar and presentation window B
│   ├── pdf/                  PDFium page rendering
│   ├── features/             Feature modules (directories only for now)
│   │   ├── file/             File
│   │   ├── presentation/     Presentation
│   │   ├── navigation/       Navigation
│   │   ├── startup_settings/ Startup Settings
│   │   └── help/             Help
│   ├── platform/             Platform integration (native minimize on macOS)
│   └── resources/            Windows resources (DPI awareness manifest, etc.)
├── tools/pdf_preview/        Standalone first-page preview tool
├── CMakeLists.txt            Build configuration
├── README.md                 Chinese README
├── README.en.md              English README
├── AGENTS.md                 Project development guidelines
└── LICENSE                   MIT License
```

## Roadmap

- Implement the interfaces and interactions of the five feature modules in window A.
- Implement file selection and presentation controls to show LaTeX Beamer PDFs in window B.
- Continue refining window integration and usability on Windows, Linux, and macOS.

## License

This project is open source under the [MIT License](LICENSE).
