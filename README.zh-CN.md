![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

# Pytyliki

**了解你的机器。测量它。保留证据。**

Pytyliki 是一个以本地优先为原则、基于原生 C11 核心的处理器系统工作站。它可发现 CPU 拓扑与可用指令集，执行有界 CPU 和内存负载，提供内存与数值原语，并在不执行被检查程序的前提下分析源码结构。

**适合：** 需要测量特定机器、而非追逐通用 benchmark 排名的系统开发者、性能工程师和技术实验室。

**核心流程：** `观察 → 测量 → 解释`

[快速开始](docs/ONBOARDING.md) · [功能矩阵](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md) · [信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [文档索引](docs/README.md)

- **处理器清单：** CPU 型号、架构、逻辑拓扑、内存与 ISA 能力；AVX 可用性会检查由操作系统管理的 XCR0 状态。
- **受限基准套件：** CPU、内存和矩阵工作负载，提供耗时与完整性检查；结果仅供本机比较，不构成硬件认证。
- **源码静态检查：** 检查受支持的源码并导出发现，不编译、不执行、不改写输入文件。
- **音频 / DSP：** PCM16 WAV 导入导出、测试音生成、低通滤波、压缩、饱和、增益与电平测量。
- **内存内核：** 类型化视图、溢出检查切片、有界 arena、回退检查点、遥测和固定块内存池。
- **TRACE 测量溯源：** 有界 C11 记录保留指标、单位、上下文、来源摘要、精确采样窗口、样本数及声明的不确定度；不兼容的上下文不会被混合比较（[设计说明](docs/TRACE_MEASUREMENT_PROVENANCE.md)）。
- **度量引擎：** 向量范数与距离、正交性、加权二次型、几何和方差运算。
- **Embedded C：** MCU 参考配置、FLASH/SRAM 预算、带掩码的模拟 MMIO 和模板生成；并非真实寄存器映射器或固件烧录器。
- **工程目录：** 66 项系统语言能力目录、14 个 CPU/MCU/虚拟 ISA 配置、APSIA 路由器及 33 项处理器/区块链系统实验室接口。
- **互操作：** 面向显式配置原生调用方的 Pytyliki C ABI v1。
- **QCS 前端：** 原生 C11 词法分析器、帧解析器、紧凑 AST 和 CLI，用于检查域与帧边界；仅做语法检查，不是编译器或硬件控制器（[规范](docs/QCS_NATIVE.md)）。

---

## 可以做什么

- **识别处理器。** 查看 CPU 型号、厂商、逻辑拓扑、内存总量和报告的 ISA 能力。
- **检查可用向量状态。** AVX 系列报告会考虑由操作系统管理的 XCR0 状态；能力检测本身不会执行 SIMD 指令。
- **运行有界负载。** 执行 CPU、内存和矩阵测试，提供重复次数、独立预热、校验和与完整性标记。
- **安全检查源码。** 运行静态诊断和 QCS 语法检查，不执行或改写被检查程序。
- **使用原生基础组件。** 操作类型化内存视图、有界 arena、内存池和数值原语。
- **交换证据。** 输出版本化 JSON 报告，并通过显式 C ABI 与调用方拥有的缓冲区集成。

## 实现状态

| 领域 | 状态 | 边界 |
|---|---|---|
| C11 处理器发现、有界 CPU/内存基准、内存与数值原语、静态诊断、版本化 C ABI | `DONE` | 本地检查与调用方持有缓冲区的原生互操作 |
| Embedded workbench 和 20 项底层硬件框架契约 | `PARTIAL` | C11 参考契约与 fake/test backend |
| 离线音频分析 | `PARTIAL` | 只读分析内存中的 mono/stereo float 缓冲区 |
| 物理 MMIO/DMA、特权目标执行、固件编程和 Pytyliki 源码编译器 | 尚未交付 | 不能从参考契约的存在推断已实现 |

契约或目录不是实现证据。硬件框架不等同于真实驱动栈。离线音频分析不是 WAV 处理器、效果器、合成器或实时引擎。详见[功能矩阵](docs/FEATURES.md)和[工程门槛](docs/ENGINEERING.md)。

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## 快速开始

要求：CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
```

### Windows (MSVC)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
```

Windows 原生工作站请参阅[入门指南](docs/ONBOARDING.md)。GUI 仅支持 Windows；项目 CI 在 Linux 和 Windows 上构建并测试 C11 核心与 CLI。此 README 不宣称 ARM64 认证。

## 信任模型

- **只读发现。** 配置分析不会修改 CPU 寄存器、亲和性、调度、电压、频率或设备设置。
- **不操作驱动或固件。** Pytyliki 不安装、更新或重新配置驱动，也不刷写固件。
- **默认本地运行。** 核心诊断不会自动发送遥测数据。
- **设计上有界。** 负载与内存操作具有明确的输入、迭代或容量限制。
- **证据优先于排名。** 结果描述特定条件下的特定机器。温度、电源策略和后台活动都会影响测量。

## 常见问题

**Pytyliki 会优化或重新配置我的 PC 吗？** 不会。硬件发现是只读的；benchmark 只测量有界负载。

# 查看 33 项区块链与处理器系统实验室功能
./build/pytyliki --systems-lab

# 生成 48 kHz PCM16 WAV 测试音
./build/pytyliki --tone-out test-tone.wav --frequency 440 --seconds 3

**Pytyliki 是编程语言或 Reaper 的替代品吗？** 不是。它是原生 C11 系统工作站和集成接口，并非第二门通用语言。

## 文档与贡献

从[入门指南](docs/ONBOARDING.md)开始，然后查看 [benchmark 统计](docs/BENCHMARK_STATISTICS.md)、[Embedded C workbench](docs/EMBEDDED_C.md)、[QCS 检查](docs/QCS_NATIVE.md)和 [Reaper 集成](docs/REAPER_INTEGRATION.md)。

贡献前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全漏洞请通过 [SECURITY.md](SECURITY.md) 报告。Pytyliki 使用 [MIT License](LICENSE)。

- **区块链与处理器系统实验室：** 提供 33 个 C API，涵盖 Merkle 证明、EVM 选择器提取、执行轨迹分析、隔离状态分叉模拟、SPSC 队列、模运算和 CPU 优化规划。ZK、跨链中继、密码学验证和 FPGA 综合需要显式适配器；不会修改物理 CPU 或固件设置。参见[实验室接口契约](docs/BLOCKCHAIN_CPU_SYSTEMS_LAB.md)。

## CI、质量与安全

GitHub Actions 在 **Ubuntu 和 Windows** 上构建并测试项目。独立的 Linux 任务会使用 AddressSanitizer 和 UndefinedBehaviorSanitizer 运行测试。每个提交的当前状态以 CMake/CTest 结果为准。

Pytyliki 遵循明确的本地操作边界：

- 处理器信息发现为只读操作；不会写入固件、BIOS/UEFI、微码、时钟、 电压、功率限制、内核、驱动或设备寄存器。
- 源代码审查不会执行或改写被扫描文件。
- 基准测试受到工作量限制，并取决于硬件、操作系统、编译器和工作负载；不保证性能提升。
- 建议性评分和规划目录不等于硬件认证，也不能证明自动优化已经实现。
- 本地音频处理使用受限的 PCM16 WAV 缓冲区。

## 兼容性

| 项目 | 当前范围 |
|---|---|
| 实现语言 | ISO C11 |
| CI 验证平台 | Windows 和 Linux |
| 桌面界面 | Windows 原生 Win32 GUI |
| 数据格式 | JSON 报告；PCM16 WAV |
| 构建与测试 | CMake + CTest |
| 未作出的声明 | macOS 支持、保证的 ARM64/x86_64 性能、生产级 RTL/FPGA 综合或自主源代码转换 |

## 文档

[TRACE 测量溯源](docs/TRACE_MEASUREMENT_PROVENANCE.md)

[架构](docs/ARCHITECTURE.md) · [内存内核](docs/MEMORY_ARENA.md) · [Embedded C](docs/EMBEDDED_C.md) · [系统语言与架构目录](docs/SYSTEMS_LANGUAGE_ARCHITECTURE_ATLAS.md) · [统一工程标准](docs/UNIFIED_ENGINEERING_STANDARD.md)


[治理准则](docs/HUMAN_FIRST_GOVERNANCE.md) · [Anatidae 设计系统](docs/ANATIDAE_DESKTOP_DESIGN_SYSTEM.md) · [UI/UX 架构](docs/UI_UX_ARCHITECTURE.md) · [12 项动效原则](docs/DISNEY_MOTION_SYSTEM.md) · [临床安全架构](docs/clinical-safety-architecture.md) · [项目契约](docs/UNIFIED_PROJECT_CONTRACT.md)
[Windows 发布版](https://github.com/Ivan-VHS/Pytyliki/releases) · [桌面构建工作流](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## Anatidae 工程准则

- **以人为本并尊重明确授权：** 硬件发现、分析和导出保持分离；报告导出、共享和遥测分别受知情同意及角色权限控制。
- **有界且安全默认：** 校验输入、溢出、切片边界和工作负载上限。处理器发现和源码审查均为只读；不会写入 BIOS/UEFI、固件、微码、驱动或设备寄存器；模拟操作必须明确标注。
- **无障碍工作台体验：** 采用一致的设计系统和清晰层级，支持键盘操作、可见焦点、足够对比度、本地化及减少动态效果。
- **有目的的动效：** 动画用于表达状态和反馈，不替代可读状态，也不应成为完成任务的前提。
- **以证据为准：** 明确区分已实现模块、参考配置、模拟功能和建议性评分；实际能力以源码和测试为准。

本节定义项目设计基线，并不表示所有建议中的功能都已实现。

## 许可证

本项目采用 [MIT 许可证](LICENSE)。

## 内存内核的额外优化

固定块池现在按字节扫描位图：跳过已完全占用的字节，并在第一个未满字节中选择第一个空闲块，保持确定性的 first-fit 分配顺序。这样可以避免逐个检查已满的块，同时不改变分配次序。测试覆盖 16 个块的填满、耗尽时拒绝分配、释放后重新使用，以及占用计数的正确性。


## 项目生态

本仓库属于由三个独立项目组成的协作体系。Reaper 负责编程语言、运行时与工作流编排；OPlague 负责只读 Windows 设备清单和驱动程序包检查；Pytyliki 负责基于 C11 的处理器、内存与数值计算核心。 See the [3 × 3 项目协作矩阵](https://github.com/Ivan-VHS/Reaper/blob/main/docs/PROJECT_FEDERATION_MATRIX.md) for the 3 × 3 cross-product, implemented interfaces, data directions and safety boundaries.

- [Reaper — 语言与编排] (https://github.com/Ivan-VHS/Reaper/blob/main/README.zh-CN.md) · [integration contract](https://github.com/Ivan-VHS/Reaper/blob/main/docs/FEDERATED_INTEGRATION.md)
- [OPlague — 设备与驱动检查] (https://github.com/Ivan-VHS/OPlague/blob/main/README.zh-CN.md) · [integration contract](https://github.com/Ivan-VHS/OPlague/blob/main/docs/FEDERATED_INTEGRATION.md)
- [Pytyliki — C11 处理器核心] (https://github.com/Ivan-VHS/Pytyliki/blob/main/README.zh-CN.md) · [integration contract](https://github.com/Ivan-VHS/Pytyliki/blob/main/docs/FEDERATED_INTEGRATION.md)
