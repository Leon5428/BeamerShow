# BeamerShow

**面向 LaTeX Beamer PDF 的轻量级跨平台演讲辅助软件**

简体中文 | [English](README.en.md)

BeamerShow 使用 C++17 和 wxWidgets 开发，支持 Windows、Linux 和 macOS。它面向使用 LaTeX Beamer 制作幻灯片并进行现场演讲的场景，希望在保持轻量与低资源占用的同时，为演讲者提供原生、清晰的两窗口演讲体验。

## 项目缘起

第二次给大一学弟学妹讲开源课程时，我在报告厅的大屏幕上使用Edge放映 LaTeX Beamer PDF，在自己的电脑上使用Typora打开 Markdown 讲稿。课前我以为这样没问题，但讲着讲着我就发现，翻幻灯片和翻讲稿需要在两个窗口之间来回切换，鼠标在两个屏幕间来回移动，讲课节奏频频被打断，那节课的讲授效果并不理想。

课后我试用了几款 Beamer PDF 放映软件。它们都很优秀，但我始终没找到完全贴合自己需求的产品，于是决定自己动手，做一个更顺手的轻量工具——它就是 BeamerShow。

## 设计目标

BeamerShow 将演讲过程拆分为两个窗口：

- **A 窗口（演讲者视图）**：软件的基础主窗口，启动后默认只显示 A。A 采用模块化设计，顶栏提供「文件、演示、导航、启动设置、帮助」五个功能入口，分别对应 `beamershow/features/` 下的 `file`、`presentation`、`navigation`、`startup_settings`、`help` 模块，各模块的交互界面显示在 A 的主工作区。
- **B 窗口（放映窗口）**：演示文件的放映窗口，仅在选择文件并开始放映时打开，采用简洁的系统标准窗口外观，提供最小化、还原和关闭按钮。

项目主要特点：

- **轻量原生**：基于 C++17 与 wxWidgets，静态链接 wxWidgets，尽量降低运行时依赖与资源占用。
- **跨平台**：同一套代码面向 Windows、Linux 和 macOS，并分别适配各平台的窗口能力。
- **模块化**：主窗口只负责导航和模块界面承载，各功能实现位于 `beamershow/features/` 下的独立目录，便于扩展和维护。

## 当前进度

当前版本为 0.1.0（开发中），已完成 A、B 两个窗口的基础外壳，尚未接入文件选择和放映流程。

| 内容 | 状态 | 说明 |
| --- | --- | --- |
| A 窗口外壳与顶栏 | 已实现 | 启动后直接显示 A；无边框窗口搭配自定义紧凑顶栏，包含五个导航入口和自定义的最小化、最大化/还原、关闭按钮 |
| 窗口行为与平台适配 | 已实现 | 支持拖动窗口和边缘缩放；Linux 下使用 GTK3 原生拖动与缩放，macOS 下启用原生最小化 |
| 初始窗口尺寸 | 已实现 | 首次打开时按当前显示器逻辑宽高的黄金分割比例（约 61.8%）确定窗口大小并居中；最小尺寸为 800×520（DIP） |
| 功能模块 | 仅目录占位 | 已建立五个模块目录，导航入口尚未绑定交互，主工作区当前为空白 |
| B 放映窗口 | 已实现外壳 | 使用系统标准标题栏和窗口控件，尚未接入放映入口和 PDF 渲染 |

因此，当前启动程序后只能看到 A 窗口外壳，暂不能打开文件或放映幻灯片。

## 技术栈

| 类别 | 选型 |
| --- | --- |
| 语言标准 | C++17 |
| GUI 框架 | wxWidgets（`core`、`base`，静态链接） |
| 构建系统 | CMake 3.20 及以上 |
| 平台适配 | Win32 / GTK3 / Cocoa（Objective-C++） |
| 支持平台 | Windows、Linux、macOS |
| 许可证 | MIT |

## 构建与运行

### 环境要求

- CMake 3.20 或更新版本
- 支持 C++17 的编译器
- 包含 `core` 和 `base` 组件的静态 wxWidgets
- Linux：GTK3 开发库（CMake 通过 `pkg-config` 查找 `gtk+-3.0`）
- macOS：支持 Objective-C++ 的编译环境（如 Xcode Command Line Tools）

### 构建步骤

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

`CMAKE_BUILD_TYPE=Release` 适用于单配置生成器（Makefiles、Ninja 等）；使用多配置生成器时，由 `--config Release` 选择配置。

CMake 必须能够找到静态 wxWidgets。在 Windows 上使用 MSYS2 UCRT64 工具链时，可将 `wxWidgets_DIR` 指向对应的 CMake 包目录：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DwxWidgets_DIR="C:/msys64/ucrt64/lib/cmake/wxWidgets-3.4"
cmake --build build --config Release
```

其他安装方式可将 `wxWidgets_DIR` 设为匹配的静态 wxWidgets CMake 包目录，或将静态版 `wx-config` 加入 `PATH`。

wxWidgets 与 MinGW 运行库采用静态链接；Windows 系统库仍由操作系统提供。

### 运行

构建完成后，运行生成的可执行文件即可看到 A 窗口：

- Windows：`BeamerShow.exe`
- Linux：`BeamerShow`
- macOS：`BeamerShow.app`

使用多配置生成器时，可执行文件位于对应的配置子目录中（例如 `build/Release/`）。目前程序仅显示 A 窗口外壳。

## 目录结构

```text
BeamerShow/
├── beamershow/
│   ├── startup/              程序入口与应用初始化
│   ├── windows/              A 主窗口及其自定义顶栏、B 放映窗口
│   ├── features/             功能模块（当前仅建立目录）
│   │   ├── file/             文件
│   │   ├── presentation/     演示
│   │   ├── navigation/       导航
│   │   ├── startup_settings/ 启动设置
│   │   └── help/             帮助
│   ├── platform/             平台适配（macOS 原生最小化）
│   └── resources/            Windows 资源文件（DPI 感知清单等）
├── CMakeLists.txt            构建配置
├── README.md                 中文 README
├── README.en.md              英文 README
├── AGENTS.md                 项目开发约定
└── LICENSE                   MIT 许可证
```

## 后续计划

- 实现 A 窗口五个功能模块的界面与交互。
- 实现文件选择和放映流程，在 B 窗口中显示 LaTeX Beamer PDF。
- 持续完善 Windows、Linux 和 macOS 下的窗口体验。

## 许可证

本项目基于 [MIT 许可证](LICENSE) 开源。
