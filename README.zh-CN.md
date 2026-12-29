# BeamerShow

一款使用 C++17 和 wxWidgets 开发、支持 Windows、Linux 和 macOS 的轻量 LaTeX Beamer PDF 演讲辅助软件。

## 当前版本

应用启动后直接打开 A 窗口。紧凑顶栏包含“文件、演示、导航、启动设置、帮助”五个选项，并与自定义窗口控制按钮整合在一起。它们依次对应 `beamershow/features/file`、`beamershow/features/presentation`、`beamershow/features/navigation`、`beamershow/features/startup_settings` 和 `beamershow/features/help`。

## 构建

所需环境：

- CMake 3.20 或更新版本
- 支持 C++17 的编译器
- 含 `core` 和 `base` 组件的静态 wxWidgets 安装

使用 CMake 配置并构建：

```sh
cmake -S . -B build
cmake --build build --config Release
```

CMake 必须能够找到静态 wxWidgets。使用 Windows MSYS2 UCRT64 时，如有需要可传入它的 CMake 包目录：

```sh
cmake -S . -B build -DwxWidgets_DIR="C:/msys64/ucrt64/lib/cmake/wxWidgets-3.4"
```

其他安装方式可将 `wxWidgets_DIR` 设为对应静态 wxWidgets 的 CMake 包目录，或将静态版 `wx-config` 放入 `PATH`。

wxWidgets 和 MinGW 运行库采用静态链接；Windows 系统库仍由操作系统提供。
