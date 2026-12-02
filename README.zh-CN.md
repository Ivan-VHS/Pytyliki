# Pytyliki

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

- **处理器洞察。** 查看 CPU 拓扑、可用指令集特性、内存信息及操作系统对向量状态的支持。
- **可重复测量。** 运行具有明确资源上限和结构化输出的 CPU、内存与矩阵负载。
- **源码诊断。** 静态分析源码并验证 QCS 语法，不执行也不改写被检查的程序。
- **数值基础组件。** 通过原生 C11 操作处理向量、距离、几何和二次型。
- **内存原语。** 使用类型化视图、溢出安全切片、有界 arena、回退检查点和固定块内存池。
- **原生互操作。** 通过版本化 C ABI 集成，使用调用方拥有的缓冲区并显式选择可信库。
- **嵌入式工作台。** 查看 MCU 配置与模拟 MMIO；C11 虚拟编程器模拟按扇区擦除、按页写入、受保护区域和回读校验，不访问真实硬件。
- **硬件契约。** 通过测试后端研究有界 RAM/MMIO 区域、目标描述、访问屏障、时钟/电源请求和固定容量 IRQ 分发。

## 为可控探索而设计

Pytyliki 默认本地运行，并始终保持明确边界。硬件发现是只读的：它不会更改 CPU 调度、亲和性、电压、频率、固件、驱动或设备配置。基准结果只描述特定机器上的特定运行，不代表通用性能排名。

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

提交修改前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全问题请按 [SECURITY.md](SECURITY.md) 报告。项目采用 [MIT License](LICENSE)。
