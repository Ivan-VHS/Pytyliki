# Pytyliki

<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan=VHS — Pytyliki" width="100%"></p>

**看清你的机器。精准测量。让每一项结果都可解释。**

Pytyliki 是一款基于精简 C11 核心的本地处理器系统工作站。它将硬件信息发现、可重复的 CPU 与内存测量、源码诊断和数值工具整合到一个清晰的工作环境中，让你不再停留于规格表，而是直接研究手中这台机器的真实证据。

**适用场景：** 需要对特定计算机进行可重复的本地测量，而不是追逐所谓通用性能排名。

**标志性流程：** `观察 → 测量 → 解释`

- 在不更改系统设置的情况下识别处理器拓扑和可用指令集。
- 运行具有明确次数、校验和与完整性结果的有界测试。
- 在本地保存结构化证据，并明确硬件访问与结果解释的边界。

[入门指南](docs/ONBOARDING.md) · [功能概览](docs/FEATURES.md) · [信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Reaper 原生执行目标](docs/REAPER_NATIVE_EXECUTION_TARGET_V1.md) · [流处理原生基础组件](docs/REAPER_STREAM_NATIVE_PRIMITIVES_V1.md)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

## 深入了解你的系统

- **识别处理器。** 查看 CPU 型号、厂商、逻辑拓扑、内存总量和报告的 ISA 能力。
- **检查可用向量状态。** AVX 系列报告会考虑由操作系统管理的 XCR0 状态；能力检测本身不会执行 SIMD 指令。
- **运行有界负载。** 执行 CPU、内存和矩阵测试，提供重复次数、独立预热、校验和与完整性标记。
- **安全检查源码。** 运行静态诊断和 QCS 语法检查，不执行或改写被检查程序。
- **使用原生基础组件。** 操作类型化内存视图、有界 arena、内存池和数值原语。
- **执行 Kaskad K3 运算。** 使用独立的 `pytyliki-k3` 程序处理严格 radix-1000 语法，并在 `int64` 范围内执行可检查的精确整数运算。
- **交换证据。** 输出版本化 JSON 报告，并通过显式 C ABI 与调用方拥有的缓冲区集成。

## 为可控探索而设计

| 领域 | 状态 | 边界 |
|---|---|---|
| C11 处理器发现、有界 CPU/内存基准、内存与数值原语、静态诊断、版本化 C ABI | `DONE` | 本地检查与调用方持有缓冲区的原生互操作 |
| Embedded workbench 和 20 项底层硬件框架契约 | `PARTIAL` | C11 参考契约与 fake/test backend |
| Kaskad K3 原生整数核心与 CLI | `IMPLEMENTED` | 严格语法和 signed `int64` 范围内的精确 checked 运算；不支持任意精度 |
| 离线音频分析 | `PARTIAL` | 只读分析内存中的 mono/stereo float 缓冲区 |
| 物理 MMIO/DMA、特权目标执行、固件编程和 Pytyliki 源码编译器 | 尚未交付 | 不能从参考契约的存在推断已实现 |

导入的配置与源码均视为不可信输入。工具只会被发现，不会被静默安装或启动。硬件相关示例属于参考契约，除非实际交付了独立的物理后端。

## 开始使用

硬件发现不会更改 CPU 调度、亲和性、电压、频率、固件、驱动或设备配置。基准测试结果描述的是特定主机上的本地运行，不是通用性能排名。

## 功能

- **处理器盘点：** CPU 拓扑、可用指令集特性和内存信息，并检查操作系统的向量状态。
- **有界测量：** CPU、内存和矩阵工作负载，具有明确的运行限制和结构化结果。
- **源码检查：** 静态诊断与 QCS 语法验证；被检查的源码不会执行或重写。
- **硬件语法结构：**C11 结构解析前端为二十种 Pytyliki 硬件构造提供目录和边界检查；尚未实现类型检查、编译、执行、RTL 综合或硬件访问。
- **SystemArray 符号运算符注册表：**C11 元数据前端描述 13 个运算符、类型签名和效果约束；尚未实现重载解析、计划求值或硬件访问。
- **MOS 开关级模型：**有界 N/P 型 MOS 理想开关网络，显式解析 high、low、floating、contended 和 indeterminate 状态。这是确定性的拓扑仿真，不是模拟/SPICE 仿真，也不访问物理设备。
- **Processor Fabric v1：**有界 C11 图模型聚合 CPU 层级、寄存器/ISA/地址空间目录、进程池及资源依赖。它验证进程图并生成确定性的建议分配计划，但不会启动任务或控制操作系统调度器。
- **Processor Fabric v2 运行层：** 通过 Windows processor groups 和 Linux sysfs 只读采集 package/die/core/thread、NUMA 与 cache-sharing 信息，并保留未知值。x86 ISA 证据区分硬件支持与操作系统可用性。建议式放置估算考虑 NUMA locality、cache pressure、SMT、带宽和负载。原生验证器检查设备身份、寄存器映射、地址范围和 DMA ownership，不映射或访问物理硬件。
- **System-array 语法前端：**有界 C11 解析器将已记录的框定别名规范化为 `system(array)`；仅做语法验证，不执行源码，也不访问硬件。
- **数值指标：** 通过稳定的原生 API 提供 C11 向量、距离、几何及二次型运算。
- **内存工具：** 类型化视图、切片溢出检查、有界 arena、回退检查点和固定块池。
- **原生互操作：** 版本化 C ABI v1，使用由调用方拥有的缓冲区；消费者必须显式指定可信库。
- **嵌入式参考工具：** MCU 配置、内存估算、起始代码生成和模拟 MMIO 掩码。这些是参考工具，不提供物理内存映射、真实设备访问或固件烧录。
- **工具链盘点：** 只读发现可用工具；不会安装或启动发现到的程序。

PCM16 WAV/DSP 处理不属于当前 Pytyliki 核心的已交付功能。依赖部分或计划中的能力前，请查阅项目契约和功能文档。

## 构建与验证

需要 CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。Win32 GUI 在 Windows 上构建。Python 仅用于可选的仓库契约辅助检查，并非 C11 核心的运行时。

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
```

### Windows (MSVC)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

试用命令行工具：

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
./build/pytyliki-mos --inverter low
./build/pytyliki-fabric --catalogues
~~~

GCC 和 Clang 可通过 -DPYTYLIKI_ENABLE_SANITIZERS=ON 启用 AddressSanitizer 与 UndefinedBehaviorSanitizer。

## 深入探索工具集

[功能概览](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md) · [基准统计](docs/BENCHMARK_STATISTICS.md) · [Embedded C 工作台](docs/EMBEDDED_C.md) · [QCS 检查](docs/QCS_NATIVE.md) · [文档索引](docs/README.md)

原生集成请参阅 [Reaper 集成](docs/REAPER_INTEGRATION.md)、[报告封装格式](docs/REPORT_ENVELOPE.md)和[底层工程规则](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md)。

## 工程原则

本地优先。资源有界。每个硬件边界都显式可见。不进行隐藏网络活动、自动安装工具、特权设备修改或固件写入。

从[入门指南](docs/ONBOARDING.md)开始，然后查看 [benchmark 统计](docs/BENCHMARK_STATISTICS.md)、[Embedded C workbench](docs/EMBEDDED_C.md)、[QCS 检查](docs/QCS_NATIVE.md)和 [Reaper 集成](docs/REAPER_INTEGRATION.md)。

K3 原生模块改编自 Kaskad 数学语义，并单独保留 Apache-2.0 许可；详见 [K3 实现边界](docs/KASKAD_K3_BOUNDED_NATIVE_V1.md) 和[第三方材料声明](THIRD_PARTY_NOTICES.md)。Pytyliki 其余部分使用 [MIT License](LICENSE)。

贡献前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全漏洞请通过 [SECURITY.md](SECURITY.md) 报告。

**工作原则：** 本地优先、设计有界、每个硬件边界都明确。
