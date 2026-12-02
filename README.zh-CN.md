![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

> **Psychoporter 666** — 架构的精确 × 探索的能量 × 可追溯的证据。[共享文档规范](https://github.com/Ivan-VHS/DAK/blob/main/docs/PSYCHOPORTER_DOCUMENTATION_STYLE_V1.md)。  
> **编辑修订 · 2026-11-28：** 更新了文档呈现与导航；保留原有作者身份、许可证条款及第三方归属信息。


[![C11 CI](https://img.shields.io/github/actions/workflow/status/Ivan-VHS/Pytyliki/ci.yml?branch=main&label=C11%20CI)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml) [![Windows build](https://img.shields.io/github/actions/workflow/status/Ivan-VHS/Pytyliki/desktop-build.yml?branch=main&label=Windows%20build)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml) [![MIT](https://img.shields.io/github/license/Ivan-VHS/Pytyliki)](LICENSE)

> 基于 C11 的本地工作站，用于处理器信息发现、有界测量、源码静态诊断和版本化原生互操作。

**项目记录：** 开发中 · CMake 项目版本 0.8.0 · C11 核心 · Windows 桌面 GUI · Windows/Linux 核心与 CLI · MIT · **文档审核：** 2026-11-27 UTC

<p align="center"><img src="assets/readme/dashboard.svg" alt="Pytyliki 项目概览" width="100%"></p>
<p align="center"><a href="assets/screenshots/pytyliki-workstation.png"><img src="assets/screenshots/pytyliki-workstation.png" alt="Pytyliki Windows 工作站" width="100%"></a></p>

## 项目用途与范围

**范围：**处理器与文件盘点、受限本地分析和诊断报告。硬件数据采集仅执行只读操作。显式且可恢复的 affinity 租约仅可将当前 Pytyliki worker 限制到操作系统已允许的逻辑处理器；不会更改全局调度、CPU online/offline、频率、电压或固件。

硬件发现不会更改 CPU 调度、亲和性、电压、频率、固件、驱动或设备配置。基准测试结果描述的是特定主机上的本地运行，不是通用性能排名。

- CPU 拓扑、ISA 与内存信息；受限 CPU/内存测量及工作负载分区示例。
- 面向应用自主管理工作线程的周期性故障分析与受限恢复计划。
- 只读 WHEA/ETW 与 Linux EDAC 遥测、可检查点恢复的 RAS 证据日志，以及可逆的当前线程放置。
- 性能分析数据导入、分析、折叠堆栈和 SVG 火焰图。
- 源码诊断、QCS 语法检查以及 MCU FLASH/SRAM 参考估算。
- 版本化 C ABI，以及包含来源和限制信息的结构化报告。

- **处理器盘点：** CPU 拓扑、可用指令集特性和内存信息，并检查操作系统的向量状态。
- **有界测量：** CPU、内存和矩阵工作负载，具有明确的运行限制和结构化结果。
- **源码检查：** 静态诊断与 QCS 语法验证；被检查的源码不会执行或重写。
- **硬件语法结构：**C11 结构解析前端为二十种 Pytyliki 硬件构造提供目录和边界检查；尚未实现类型检查、编译、执行、RTL 综合或硬件访问。
- **20 域 Processor Studio：**基于 C11 的有界参考模型，涵盖 20 个处理器工程域、经过检查的逻辑地址布局、寄存器状态折叠、事务、确定性的四 worker 计划、trace 以及 Reaper 兼容 JSON 报告。它不会创建线程，也不会访问物理总线、MMIO、DMA 或固件。
- **SystemArray 符号运算符注册表：**C11 元数据前端描述 13 个运算符、类型签名和效果约束；尚未实现重载解析、计划求值或硬件访问。
- **MOS 开关级模型：**有界 N/P 型 MOS 理想开关网络，显式解析 high、low、floating、contended 和 indeterminate 状态。这是确定性的拓扑仿真，不是模拟/SPICE 仿真，也不访问物理设备。
- **Processor Fabric v1：**有界 C11 图模型聚合 CPU 层级、寄存器/ISA/地址空间目录、进程池及资源依赖。它验证进程图并生成确定性的建议分配计划，但不会启动任务或控制操作系统调度器。
- **Processor Fabric v2 运行层：** 通过 Windows processor groups 和 Linux sysfs 只读采集 package/die/core/thread、NUMA 与 cache-sharing 信息，并保留未知值。x86 ISA 证据区分硬件支持与操作系统可用性。建议式放置估算考虑 NUMA locality、cache pressure、SMT、带宽和负载。原生验证器检查设备身份、寄存器映射、地址范围和 DMA ownership，不映射或访问物理硬件。
- **System-array 语法前端：**有界 C11 解析器将已记录的框定别名规范化为 `system(array)`；仅做语法验证，不执行源码，也不访问硬件。
- **数值指标：** 通过稳定的原生 API 提供 C11 向量、距离、几何及二次型运算。
- **GORN 数学语言框架：** 提供异构数学方言目录、显式 C11 解析器适配接口和有界规范 IR。内置配置目前不是完整的数学解析器或证明内核。
- **内存工具：** 类型化视图、切片溢出检查、有界 arena、回退检查点和固定块池。
- **原生互操作：** 版本化 C ABI v1，使用由调用方拥有的缓冲区；消费者必须显式指定可信库。
- **嵌入式参考工具：** MCU 配置、内存估算、起始代码生成和模拟 MMIO 掩码。这些是参考工具，不提供物理内存映射、真实设备访问或固件烧录。
- **工具链盘点：** 只读发现可用工具；不会安装或启动发现到的程序。
- **处理器语言工作台：** 66 个唯一的汇编器、系统语言、VM/IR 和 HDL 配置；有界结构检查、目标兼容性校验以及不执行工具的参数计划。

- **Reaper 机器人核心：**提供十三组确定性操作，涵盖传感器处理、几何、运动学、轨迹、执行器限幅、PID 控制、多轴同步、安全监督、数据帧编解码和仿真。寄存器组仅为进程内模拟器，不访问物理 MMIO。

需要 CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。WHEA 适配器用于 Windows；Linux EDAC 适配器可选，需要 Rust stable/Cargo。Swift 和 Node.js 22 仅用于独立证据消费者。

## 神经网络框架套件

C11 核心新增六个有界神经网络框架：Sokk（前馈拓扑）、Above AL（版本化契约）、Jumpju（显式启用的 SGD 训练）、Diogo（批量推理）、Ghostery（本地隐私策略检查）和 SELITOL（节点契约验证）。v1 使用调用方提供的缓冲区和 CPU 密集型网络；不宣称支持 GPU、生成式/Transformer 模型或网络联邦训练。参见[套件契约](contracts/neuro-suite.v1.json)和[技术文档](docs/NEURO_SUITE.md)。

## 构建与验证

需要 CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。Win32 GUI 在 Windows 上构建。Python 仅用于可选的仓库契约辅助检查，并非 C11 核心的运行时。

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

Linux 下可先运行：

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
./build/pytyliki-mos --inverter low
./build/pytyliki-fabric --catalogues
~~~


Windows 事件日志查看与有界故障历史分析：

```sh
./build/pytyliki --thread-recovery tests/fixtures/processor_thread_recovery.csv
./build/pytyliki --thread-recovery-demo
# 仅 Windows：只读读取 WHEA 元数据
./build/pytyliki --ras-whea
```

PTFR 仅为应用程序管理的 worker 提供建议性恢复决策。WHEA 记录仍属于系统级证据；不会自动推断错误严重性或 worker 归属。

## 规格与集成

GCC/Clang 构建可通过 `-DPYTYLIKI_ENABLE_SANITIZERS=ON` 启用 AddressSanitizer 和 UndefinedBehaviorSanitizer。

## 接口与生态

| 接口 | 作用 | 边界 |
|---|---|---|
| `pytyliki.c-abi.v1` | 原生指标 API | 显式库路径；缓冲区归调用方所有 |
| `octa.pyramid.peer-mesh.v1` | 对等节点契约 | 版本化元数据和显式请求 |
| Reaper | 可选指标消费者 | 仅在显式启用并提供可信 ABI 兼容库时使用原生 FFI |
| OPlague | 可选指标消费者 | 显式选择可信库；不允许隐式加载 |

这些集成不会授予硬件权限，也不会扩大工作站只读硬件发现的范围。


## 文档

- [功能概览](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md)
- [GORN 框架](docs/GORN_FRAMEWORK.md) — 异构数学语言及其实现成熟度边界。
- [基准统计](docs/BENCHMARK_STATISTICS.md) · [Embedded C 参考工作台](docs/EMBEDDED_C.md)
- [处理器语言工作台](docs/PROCESSOR_LANGUAGE_WORKBENCH.md) — 66 个唯一配置、静态检查和不执行工具的构建计划。
- [QCS 原生检查](docs/QCS_NATIVE.md) · [文档索引](docs/README.md)
- [发布流程](docs/RELEASE.md) · [报告封装格式](docs/REPORT_ENVELOPE.md)
- [Reaper 集成](docs/REAPER_INTEGRATION.md) · [生态共享标准](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md)

## 安全与贡献

将导入的配置和源码视为不可信输入。保持分析过程有界且确定。不要添加隐藏网络活动、特权硬件修改、自动安装工具或写入固件/设备的行为。

修改前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全问题请按照 [SECURITY.md](SECURITY.md) 报告。本仓库采用 [MIT](LICENSE) 许可证。

---
<p align="center"><sub>Pytyliki · README 审核 2026-11-27 UTC</sub></p>

## 相关数学研究

[维尤年科 K3 理论 v0.4.0 提案](https://github.com/Ivan-VHS/Kaskad/pull/36)记录了基数 1000 完备化的 CRT 分解及唯一的无限位置系数序列。这只是外部数学参考；不会增加运行时/构建依赖，也不会改变本仓库的行为、API、格式或许可证。详见[本地研究说明](docs/VYUNENKO_K3_RESEARCH_REFERENCE.md)。
