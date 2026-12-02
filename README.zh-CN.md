![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

# Pytyliki

**了解机器，诚实测量。**

Pytyliki 是一款面向系统开发者、性能工程师和技术实验室的本地处理器系统工作站。它将只读硬件发现、受限 CPU 与内存测试、源代码诊断、本机工具和结构化报告整合到一个可检查的工作流程中。

**适用场景：** 需要对特定计算机进行可重复的本地测量，而不是追逐所谓通用性能排名。

**标志性流程：** `观察 → 测量 → 解释`

- 在不更改系统设置的情况下识别处理器拓扑和可用指令集。
- 运行具有明确次数、校验和与完整性结果的有界测试。
- 在本地保存结构化证据，并明确硬件访问与结果解释的边界。

[入门指南](docs/ONBOARDING.md) · [功能概览](docs/FEATURES.md) · [信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Reaper 原生执行目标](docs/REAPER_NATIVE_EXECUTION_TARGET_V1.md) · [流处理原生基础组件](docs/REAPER_STREAM_NATIVE_PRIMITIVES_V1.md)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

---

## 实现状态与证据

当前项目契约及与源代码相关的验证明确了以下边界：

| 领域 | 状态 | 范围 |
|---|---|---|
| C11 处理器发现、受限基准测试、内存与数值基础组件、静态源码诊断、版本化 C ABI | `DONE` | 本地检查，以及通过调用方拥有的缓冲区进行原生互操作 |
| 嵌入式参考工作台和 20 项底层硬件框架契约 | `PARTIAL` | 有界 C11 参考契约和 fake/test 后端；尚无物理 MMIO/DMA 后端、特权目标执行、固件烧录或 Pytyliki 源码编译器 |
| 离线音频分析 | `PARTIAL` | 只读分析内存中的单声道/立体声 float 缓冲区；不是 WAV 处理器、效果器机架、合成器或实时引擎 |

`DONE` 表示已有交付代码及相应验证。`PARTIAL` 表示仅交付了明确限定的部分。`STUB` 表示占位实现，`MISSING` 表示仓库中不存在，`DEPRECATED` 表示已被替代。仅有契约、目录条目或路线图不能证明功能已实现。详见[功能矩阵](docs/FEATURES.md)和[工程验证门槛](docs/ENGINEERING.md)。

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![README parity](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**了解你的机器。在明确边界内测量。只相信证据。**

Pytyliki 是一款以原生 C11 核心构建的本地处理器系统工作站。它检查处理器能力与拓扑，运行有界 CPU 和内存负载，提供内存与数值基础组件，并在不执行被检查程序的前提下验证源码结构。

Pytyliki 将特定机器上的观察结果转换为结构化数据。一次运行不会成为普遍的性能结论。

![Pytyliki Win32 工作站](assets/screenshots/pytyliki-workstation.png)

*原生 Win32 工作站。桌面应用仅支持 Windows。*

### CLI 输出示例

以下展示的是 `--profile` 输出格式；尖括号中的字段在运行时检测，并非固定的参考值。

~~~text
Architecture: <runtime architecture>
CPU: <runtime CPU model>
Vendor: <runtime vendor>
Logical processors: <detected count>
Family/model: <family>/<model>
Physical memory: <MiB> MiB | available: <MiB> MiB
ISA: SSE2=<0|1> SSE4.2=<0|1> AVX-HW=<0|1> OSXSAVE=<0|1> AVX-OS=<0|1> AVX-usable=<0|1> AVX2-usable=<0|1> AVX512F-usable=<0|1> AES=<0|1> FMA-usable=<0|1> virtualization=<0|1>
AVX-family usable flags include OS-managed XCR0 vector-state validation; capability reporting does not execute SIMD instructions.
~~~

三次运行的测试套件会将预热与正式测量分开报告：

~~~text
Suite: 3 run(s), 1 warm-up | integer mean <ms> ms | checksum <value> | integrity <PASS|CHECK>
~~~

如需结构化输出，`--profile --suite --repeat 3 --json` 会生成带版本的 `pytyliki.report.v1` 封装。其套件部分使用 `pytyliki.suite.v1`，包含每次运行的校验和、完整性标志与统计数据。

## 安全契约

Pytyliki 为硬件检查和本地负载设定明确边界：

- **只读处理器发现。** 配置文件读取处理器身份、拓扑、内存和报告的 ISA 状态，不会更改 CPU 寄存器、调度、亲和性、电压或频率。
- **不执行驱动或固件操作。** Pytyliki 不安装、更新或重新配置驱动，不刷写固件，也不修改设备配置。
- **没有隐藏网络活动。** 核心诊断在本地运行，不会自动发送遥测。可选集成必须由用户明确选择并配置。
- **负载有界。** 诊断与基准测试路径使用明确的输入、迭代次数或容量上限。测量结果不是实时性保证。
- **模拟不等于访问真实硬件。** 嵌入式寄存器和内存契约使用 fake/test backend。这些参考模型不意味着已经提供物理 MMIO/DMA 后端或固件编程器。
- **不信任的输入始终不可信。** 导入的配置与被检查的源码都视为外部数据。工具不会被悄悄安装或启动。

## 开始使用

**环境要求：** CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。

### Linux

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --partition 10000 8 256
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-metrics --demo
~~~

### Windows (MSVC)

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --partition 10000 8 256
~~~

在 Visual Studio 和其他多配置生成器中，可执行文件位于 `build/Release`。单配置生成器会将其直接放在 `build` 目录中。

### Sanitizer 构建（GCC / Clang）

~~~sh
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
~~~

**平台边界：** 仓库 CI 在托管的 Ubuntu 和 Windows runner 上构建并测试 C11 核心/CLI，并单独运行 Linux ASan/UBSan job。Win32 GUI 仅在 Windows 上构建。本 README 不声明 ARM64 认证或具体的 Windows/Linux 最低版本；其他 CPU/OS 目标必须提供独立的构建与测试证据。

## 能力

### 硬件与测量

- **处理器发现。** 检查 CPU 身份、逻辑拓扑、内存总量和可用内存。
- **指令集验证。** 报告 SSE、AVX、AVX2、AVX-512、AES 和 FMA 标志，并在适用时检查由操作系统管理的扩展向量状态。
- **有界测量。** 运行 CPU、内存与矩阵负载，并记录固定工作参数、重复次数、校验和与完整性结果。

### 内存、数值与诊断

- **内存原语。** 使用类型化视图、溢出检查切片、有界 arena、回退检查点和固定块内存池。
- **数值基础组件。** 使用原生 C11 操作处理向量、距离、几何和二次型。
- **源码诊断。** 检查源码结构并验证 QCS 语法，不执行或改写被检查的程序。

### 嵌入式与原生集成

- **嵌入式参考。** 查看 MCU 配置、内存预算和起始模板。除非交付独立且经过资格验证的物理后端，否则 MMIO 示例仅为模拟。
- **硬件契约。** 通过 fake/test backend 研究有界 RAM/MMIO 区域、目标描述符、访问屏障、时钟/电源请求和固定容量中断分发。
- **20 个原生硬件框架。** 提供地址空间、内存布局、DMA 描述符、CPU/MMIO、IRQ、原子操作、ABI、freestanding、能力控制和系统验证契约。这是带有 fake-backend 测试的 C11 参考桥接层，并非物理驱动栈，也不代表 Pytyliki 编译器已完成。详见 [v1 规范](docs/NATIVE_HARDWARE_FRAMEWORKS_V1.md)。
- **原生互操作。** 通过版本化 C ABI 集成，使用调用方拥有的缓冲区并显式选择库。请参阅 Reaper 集成与报告封装契约。

## 为可控调查而构建

Pytyliki 将观察、规划和状态变更分开。处理器发现是只读的；基准结果描述特定负载下的一台机器，并会随温度、电源策略和后台活动变化。它们不是通用排名。

底层硬件契约是一种边界模型，而不是设备驱动程序。物理 MMIO、DMA、固件编程和特权目标操作需要独立的目标专用实现与明确授权。

## 探索工具集

[功能概览](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md) · [基准统计](docs/BENCHMARK_STATISTICS.md) · [Embedded C 工作台](docs/EMBEDDED_C.md) · [QCS 检查](docs/QCS_NATIVE.md) · [文档索引](docs/README.md) · [入门指南](docs/ONBOARDING.md)

原生集成请参阅 [Reaper 集成](docs/REAPER_INTEGRATION.md)、[报告封装格式](docs/REPORT_ENVELOPE.md)、[安全与信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md)和[底层工程规则](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md)。

## 简明说明

Pytyliki 观察计算机、记录可检测到的事实，并运行小规模受控测试。它不会维修、超频、重新配置或升级机器。一次基准测试只是一次测量，不是对所有计算机的承诺。新读者可以从[入门指南](docs/ONBOARDING.md)开始。

## 工程原则与贡献

本地优先。设计上有界。每个硬件边界都必须显式。每项结果都应当可解释。

提交更改前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全漏洞请按照 [SECURITY.md](SECURITY.md) 报告。Pytyliki 使用 [MIT License](LICENSE) 发布。

