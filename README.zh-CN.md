# Pytyliki

**基于 C11 的处理器诊断与可重复测量工具集。**

Pytyliki 检查主机处理器能力，并运行有界 CPU、内存和数值工作负载。每项结果都会记录机器信息、运行配置和校验数据。用户可通过原生 CLI 或 Pytyliki Workbench 桌面界面使用这些功能。

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## 桌面应用

[**下载 Pytyliki Workbench — Windows x64**](https://github.com/Ivan-VHS/Pytyliki/releases)

便携版包含桌面工作台及其原生 CLI 依赖。版本标签 v* 会构建 ZIP 并将其附加到 GitHub Release。受支持的桌面路径通过专用 C11 适配器调用处理器配置和有界测量 API；历史上命令繁多且尚未协调的 CLI 不属于该路径。

构建原生 Workbench 后端，并从源码启动桌面界面：

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" desktop/pytyliki_desktop.py
~~~

## 功能与边界

| 子系统 | 当前职责 | 边界 |
|---|---|---|
| 处理器配置 | 身份、逻辑拓扑、内存和报告的 ISA 能力 | 只读主机信息 |
| 测量套件 | 有界 CPU、内存和数值工作负载 | 结果仅适用于记录的主机和运行 |
| 结果格式 | 版本化 pytyliki.report.v1 JSON | 测量证据，不是通用排名 |
| 内存原语 | 已检查的视图、切片、arena 和 pool | 边界明确，生命周期由调用方控制 |
| 源码诊断 | 检查源码并报告诊断信息 | 不会暗中编译、运行或改写输入 |
| 嵌入式示例 | MCU、寄存器和 MMIO 契约 | fake/test 后端，不访问真实设备 |

处理器发现不会更改寄存器、时钟、电压、CPU 亲和性、调度、固件或设备。嵌入式 MMIO 和 DMA 示例只是测试模型，不会访问真实硬件。

历史文件 src/win_gui.c 默认不参与构建，因为它引用已移除的 src/dsp.h 接口。受支持的 Pytyliki Workbench 位于 desktop/pytyliki_desktop.py：它调用经过验证的原生 CLI 来读取处理器配置并执行有界测量，不会调整硬件。

## 数据流

~~~text
主机处理器
     |
     v
只读配置
     |
     +----> 有界测量套件
                    |
                    v
             统计数据和校验和
                    |
                    v
             pytyliki.report.v1
~~~

每项测量都对应一台主机、一个构建、一个工作负载和一次运行。比较结果时请记录重复次数。ISA 能力报告不代表每条所列指令都实际执行过。

## 环境要求

- CMake 3.16 或更新版本。
- C11 编译器：GCC、Clang 或 MSVC。
- Git。
- 桌面 Workbench 需要 Python 3.10+ 和 Tkinter。Tkinter 随标准 Windows Python 发行版提供。
- 目前单独发布的桌面安装包面向 Windows。

## 构建受支持的原生 Workbench

Windows 和 MSVC：

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
.\build\Release\pytyliki-workbench-cli.exe --profile --json
.\build\Release\pytyliki-workbench-cli.exe --suite --repeat 3 --json
~~~

Linux 和 GCC 或 Clang：

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --target pytyliki-workbench-cli
./build/pytyliki-workbench-cli --profile --json
./build/pytyliki-workbench-cli --suite --repeat 3 --json
~~~

独立的历史多命令程序 src/cli.c 仍用于 API 协调工作，不属于桌面发布路径。请勿将其用作 Workbench 后端。

## Workbench 命令

- --profile --json：只读报告 CPU 身份、内存和 ISA 能力。
- --suite --repeat 1..10 --json：先执行一次预热，再运行有界 CPU、内存和矩阵测量，并为每次运行生成校验和。
- JSON 输出使用 pytyliki.report.v1 格式。


## 构建选项

| 选项 | 默认值 | 用途 |
|---|---:|---|
| BUILD_TESTING | 项目默认值 | 配置测试目标 |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | 使用 GCC 或 Clang 启用 ASan 和 UBSan |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | 启用可选的只读 Linux EDAC 适配器 |
| PYTYLIKI_BUILD_LEGACY_WIN32_GUI | OFF | 启用已取代的 Win32 GUI 源码；它不属于受支持的 Workbench |
| REAPER_SOURCE_DIR | 空 | 为可选 PytyRe 桥接指定本地 Reaper 检出目录 |

可选的伙伴仓库集成不会自动下载。启用时请提供可信的本地源码路径。

## 架构与文档

- [架构](docs/ARCHITECTURE.md)
- [功能矩阵与实现边界](docs/FEATURES.md)
- [首次构建和结果说明](docs/ONBOARDING.md)
- [安全与信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [文档索引](docs/README.md)
- [贡献指南](CONTRIBUTING.md)

Pytyliki 按 [Apache-2.0](LICENSE) 许可发布。

## 共享视觉系统

本仓库遵循 [IVHS Triad 22 色彩系统](design-system/IVHS_COLOR_SYSTEM_V1.md)。运行 python design-system/validate_palette.py 可验证标准的 22 色令牌契约。

## 新贡献者资源

- [开始使用](GETTING_STARTED.zh-CN.md) — 构建、运行并验证第一个受支持流程。
- [常见问题](FAQ.zh-CN.md) — 解答常见问题并说明项目边界。
