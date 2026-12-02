![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)


## 🧸 儿童小课堂

**这是什么？** Pytyliki 是一个谨慎的小助手：它读取电脑的处理器和内存信息，再运行范围有限的小测试。

**怎样开始？** 先看上面的 **Build and verify**。第一次构建时请让成年人或维护者帮忙，只使用文档列出的命令。

**请记住：** 它负责观察和测量，不会更改 CPU 设置、安装驱动、刷写固件或重新配置设备。一次基准测试只是一次小测试，不代表所有电脑的表现。

**小词典：** CPU = 电脑的计算器；RAM = 临时工作桌；只读 = 只看，不改。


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
- **GodRa 跨语言层：** 面向 `.gdr` 数学源码的可移植 C11 前端，以及与 Reaper 共用的 GDX/1 `.gdx` 交换容器；提供确定性的语法检查，不执行源码。`⊢` 表示待证明义务，不代表定理已被证明。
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
- [QCS 原生检查](docs/QCS_NATIVE.md) · [机器语言框架注册表](docs/MACHINE_LANGUAGE_FRAMEWORKS.md) · [100 条底层规则](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md) · [文档索引](docs/README.md)
- [发布流程](docs/RELEASE.md) · [报告封装格式](docs/REPORT_ENVELOPE.md)
- [Reaper 集成](docs/REAPER_INTEGRATION.md) · [生态共享标准](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md)

## 安全与贡献

将导入的配置和源码视为不可信输入。保持分析过程有界且确定。不要添加隐藏网络活动、特权硬件修改、自动安装工具或写入固件/设备的行为。

修改前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全问题请按照 [SECURITY.md](SECURITY.md) 报告。本仓库采用 [MIT](LICENSE) 许可证。

---
<p align="center"><sub>Pytyliki · README 审核 2026-11-27 UTC</sub></p>

## 相关数学研究

[维尤年科 K3 理论 v0.4.0 提案](https://github.com/Ivan-VHS/Kaskad/pull/36)记录了基数 1000 完备化的 CRT 分解及唯一的无限位置系数序列。这只是外部数学参考；不会增加运行时/构建依赖，也不会改变本仓库的行为、API、格式或许可证。详见[本地研究说明](docs/VYUNENKO_K3_RESEARCH_REFERENCE.md)。
