# Pytyliki：C11 处理器系统工作台

![Pytyliki — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** 作品集采用统一的视觉外壳；每个产品自身的用途、技术边界、成熟度与身份仍是首要准则。

> **Product system:** [PRODUCT_SYSTEM.md](PRODUCT_SYSTEM.md)

**应用控制中心：** [Control Center](control-center/) · [Карта системы](CONTROL_CENTER.md).


![Pytyliki unified UI/UX hero](docs/uiux/hero.svg)

**统一 UI/UX 2026：** 共享组件、无障碍与动效规范；[50 种产品 UX 模式规范](docs/UTKA_UNIFIED_UI_UX_2026.md)（设计目录，不代表功能已经实现）。


**基于 C11 的处理器诊断与可重复测量工具集。**

Pytyliki 检查主机处理器能力，并运行有界 CPU、内存和数值工作负载。它记录机器信息、运行配置和结果证据。用户可以使用原生命令行工具或 Pytyliki Workbench 桌面界面。

Pytyliki 是一款基于原生 C11 核心的本地处理器系统工作站。它将机器信息发现、有界测量和源码检查转化为可重复、可比较、可审查的结构化结果。


## 桌面应用

[**下载 Pytyliki Workbench — Windows x64**](https://github.com/Ivan-VHS/Pytyliki/releases)

便携发行包包含桌面工作台及其原生 CLI 依赖。版本标签 (v*) 会构建 ZIP 并将其附加到 GitHub Release。受支持的桌面路径使用专用 C11 适配器调用处理器配置和有界测量 API，不会引入尚未协调完成的历史全命令 CLI。

从源代码构建原生工作台后端并运行桌面界面：

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" --add-data "catalogs/workbench-capabilities.v1.json;catalogs" --add-data "tools/memory_insights.py;tools" desktop/pytyliki_desktop.py
~~~

## 能力与边界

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

[快速入门](docs/ONBOARDING.md) · [功能与成熟度](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md) · [TRACE 测量账本](docs/PYTYLIKI_TRACE_LEDGER_V1.md) · [安全边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [文档索引](docs/README.md)

## 功能

- **处理器发现。** 查看 CPU 型号、逻辑拓扑、内存总量和报告的指令集能力。
- **验证向量状态可用性。** AVX 系列能力会考虑由操作系统管理的 XCR0 状态；能力报告本身不会执行 SIMD 指令。
- **有界工作负载测量。** 运行 CPU、内存和矩阵测试，明确重复次数、预热阶段、校验和与完整性标记。
- **保留测量证据。** TRACE 账本记录经过验证的运行，并比较兼容的观测结果，不会暗中轮询硬件或写入文件。
- **不执行源码的静态检查。** 静态诊断和 QCS 检查源码结构，不执行或改写被检查的程序。
- **原生基础组件。** 提供类型化内存视图、经过检查的切片、有界 arena、固定块池和数值原语。
- **Kaskad K3 原生算术。** 独立的 C11 程序 `pytyliki-k3` 支持严格 radix-1000 解析、规范化格式和有符号 `int64` 范围内的安全算术。
- **结构化结果交换。** 版本化 JSON 报告和使用调用方缓冲区的版本化 C ABI。

## 已交付范围与限制

| 领域 | 当前状态 | 状态含义 |
|---|---|---|
| 处理器配置 | 身份、逻辑拓扑、内存和报告的 ISA 能力 | 只读主机检查 |
| 测量套件 | 有界 CPU、内存和数值工作负载 | 结果仅适用于记录的主机和运行 |
| 结果格式 | 版本化 pytyliki.report.v1 JSON | 测量证据，不是通用排名 |
| 内存原语 | 已检查的视图、切片、arena 和 pool | 明确边界与调用方负责的生命周期 |
| 源码诊断 | 检查源代码并报告诊断 | 不会暗中编译、执行或改写输入 |
| 嵌入式示例 | MCU、寄存器和 MMIO 契约 | fake/test 后端，不访问真实设备 |

处理器探测不会修改寄存器、时钟、电压、亲和性、调度、固件或设备。嵌入式 MMIO 和 DMA 示例仅为测试模型，不会访问真实硬件。

受支持的 Pytyliki Workbench 位于 desktop/pytyliki_desktop.py：它调用经过验证的原生 CLI 检查处理器并执行有界测量，不会调整硬件。

## 数据流

~~~text
host processor
     |
     v
read-only profile
     |
     +----> bounded measurement suites
                    |
                    v
             statistics + checksums
                    |
                    v
             pytyliki.report.v1
~~~

一次测量是针对特定主机、构建、工作负载和运行的证据。比较结果时请记录重复次数设置。ISA 能力报告并不能证明报告中的每条指令都实际执行过。

## 环境要求

- CMake 3.16 或更高版本。
- C11 编译器：GCC、Clang 或 MSVC。
- Git。
- 桌面工作台需要 Python 3.10+ 和 Tkinter（标准 Windows Python 发行版通常已包含 Tkinter）。
- 当前独立桌面软件包的发布目标平台是 Windows。

## 构建受支持的原生工作台

Windows（MSVC）：

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
.\build\Release\pytyliki-workbench-cli.exe --profile --json
.\build\Release\pytyliki-workbench-cli.exe --suite --repeat 3 --json
~~~

Linux（GCC 或 Clang）：

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --target pytyliki-workbench-cli
./build/pytyliki-workbench-cli --profile --json
./build/pytyliki-workbench-cli --suite --repeat 3 --json
~~~

独立的历史多命令可执行文件 (`src/cli.c`) 为 API 协调而保留，不用于桌面发行路径。不要将其用作工作台后端。

## Workbench 命令

- `--profile --json`：只读报告 CPU 身份、内存和 ISA 能力。
- `--suite --repeat 1..10 --json`：先进行一次预热，然后执行有界 CPU、内存和矩阵测量，并记录每次运行的校验和。
- JSON 输出使用 `pytyliki.report.v1` 格式。


## 构建选项

| 选项 | 默认值 | 用途 |
|---|---:|---|
| BUILD_TESTING | 项目默认值 | 配置测试目标 |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | 使用 GCC 或 Clang 启用 ASan 和 UBSan |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | 启用可选的只读 Linux EDAC 适配器 |
| REAPER_SOURCE_DIR | 空 | 为可选 PytyRe 桥接指定本地 Reaper checkout |

可选的同级项目集成不会自动下载。启用时请提供可信的本地源代码路径。

## 架构与文档

- [架构](docs/ARCHITECTURE.md)
- [功能矩阵与实现边界](docs/FEATURES.md)
- [首次构建与结果解读](docs/ONBOARDING.md)
- [安全与信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [文档索引](docs/README.md)
- [统一文档标准](docs/UNIFIED_DOCUMENTATION_STANDARD.md)
- [文档控制](docs/DOCUMENTATION_CONTROL.md)
- [参与贡献](CONTRIBUTING.md)

Pytyliki 采用 [Apache-2.0](LICENSE) 许可证发布。

## 共享视觉系统

本仓库采用 [IVHS Triad 22 色彩系统](design-system/IVHS_COLOR_SYSTEM_V1.md)。使用 `python design-system/validate_palette.py` 验证规范的 22 色令牌契约。


## 新贡献者资源

- [入门指南](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [常见问题](FAQ.md) — answers to common beginner questions and project boundaries.
