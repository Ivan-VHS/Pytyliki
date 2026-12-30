# Pytyliki：C11 处理器系统工作台

![Pytyliki — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** 作品集采用统一的视觉外壳；每个产品自身的用途、技术边界、成熟度与身份仍是首要准则。

<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS — Pytyliki" width="100%"></p>

**看清你的机器。精准测量。让每一项结果都可解释。**

Pytyliki 是一款基于原生 C11 核心的本地处理器系统工作站。它将机器信息发现、有界测量和源码检查转化为可重复、可比较、可审查的结构化结果。

设计原则：**观察 → 测量 → 解释**。每项能力都有明确范围；参考契约不会被描述成已经交付的硬件功能。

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
| C11 处理器发现、有界 CPU/内存工作负载、内存和数值原语、静态诊断、版本化 C ABI | **DONE** | 已交付的本地检查与原生互操作 |
| 嵌入式工作台和底层硬件契约 | **PARTIAL** | 参考契约与模拟/测试后端；不是物理 MMIO 或 DMA |
| Kaskad K3 原生整数引擎和 CLI | **IMPLEMENTED** | 精确语法与有符号 `int64` 范围内的检查算术 |
| 离线音频分析 | **PARTIAL** | 只读内存中的 mono/stereo 缓冲区 |
| 物理设备访问、固件编程和 Pytyliki 源码编译器 | **NOT SHIPPED** | 目录、契约或路线图不代表功能已交付 |

**DONE** 必须有已交付实现和相应验证。**PARTIAL** 只表示明确列出的已实现部分。**STUB**、**MISSING** 和 **DEPRECATED** 保持其字面含义。参见[功能矩阵](docs/FEATURES.md)与[工程门槛](docs/ENGINEERING.md)。

## 构建与验证

**要求：** CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。原生核心及 CLI 可移植；桌面 GUI 是 Windows/Win32 应用。

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
```

可选的 Rust EDAC 和 Reaper 集成由 CMake 选项控制，标准原生构建不依赖它们。

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
```

GCC/Clang 的 sanitizer 构建使用 `-DPYTYLIKI_ENABLE_SANITIZERS=ON`。标准开发流程见 [CONTRIBUTING.md](CONTRIBUTING.md)。

## 信任与安全边界

- 处理器发现仅执行只读操作。Pytyliki 不修改 CPU 寄存器、调度、亲和性、电压或频率。
- 它不会安装、更新或重新配置驱动，不会刷新固件，也不会修改设备配置。
- 核心诊断在本地运行，不发送自动遥测。可选集成需要明确选择和配置。
- 工作负载与解析器有明确限制。基准结果只描述特定机器上的特定运行，不构成通用性能排名。
- MMIO/寄存器示例使用模拟或测试后端，不代表已具备物理硬件访问能力。
- 导入的配置和被检查的源码均视为不可信输入；工具不会被静默安装或启动。

## 项目导航

| 主题 | 入口文档 |
|---|---|
| 首次运行与 CLI | [入门指南](docs/ONBOARDING.md) |
| 功能与实现状态 | [功能矩阵](docs/FEATURES.md) |
| 架构与模块职责 | [架构](docs/ARCHITECTURE.md) |
| 测量来源与历史 | [TRACE 账本](docs/PYTYLIKI_TRACE_LEDGER_V1.md) |
| C ABI 与报告格式 | [报告封装](docs/REPORT_ENVELOPE.md) |
| 数学与数值契约 | [数学索引](math/README.md) |
| 架构决策 | [ADR](docs/adr/README.md) |

## 工作站界面

下图是 Pytyliki 工作站 UI 的实际截图，展示的是宿主操作系统中的应用界面；它不代表内核权限或物理设备控制能力。

![Pytyliki 工作站 UI 截图](assets/screenshots/pytyliki-workstation.png)

更多界面信息：[工作站预览](assets/pytyliki-workstation-preview.svg)与[仪表盘视觉图](assets/readme/dashboard.svg)。

Kaskad K3 组件保留独立的 Apache-2.0 来源与许可；Pytyliki 其余部分采用 [MIT License](LICENSE)。参见[第三方声明](THIRD_PARTY_NOTICES.md)。修改代码前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)，漏洞报告请遵循 [SECURITY.md](SECURITY.md)。

**看清机器。在有界范围内测量。只相信证据。**
