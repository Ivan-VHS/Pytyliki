# Pytyliki

<p align="center"><strong>面向主机检查、受限测量与 Embedded C 工作流的原生 C11 工作台。</strong></p>
<p align="center">[English (US)](README.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md)</p>

<p align="center"><img src="assets/pytyliki-workstation-preview.svg" alt="Pytyliki Workbench" width="100%"></p>

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml) [![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml) [![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

[Project Atlas](https://cdn.jsdelivr.net/gh/Ivan-VHS/Pytyliki@main/PROJECT_ATLAS.html) · [Machine-readable manifest](project-atlas/atlas.json) · [Atlas builder and validator](tools/project_atlas.py)

## 项目概览

Pytyliki 将原生 C11 核心、主机检查工具、范围受限的基准负载、结构化报告和 Windows 桌面 Workbench 整合在一起。Embedded C 工作区连接开发者自行安装和维护的工具链。项目强调公开主机能力、测量假设与功能边界，而不是用不透明的基准分数掩盖细节。

## 核心能力

- 检查 CPU 拓扑、内存信息以及主机报告的 ISA 能力。
- 运行带结果校验和的、范围受限的 CPU、内存和数值工作负载。
- 使用纯 CPU 的 Software GPU 回退实现受限向量/矩阵计算和 RGBA8 光栅化。
- 导出带版本的 `pytyliki.report.v1` JSON，供后续检查。
- 管理 Embedded C 项目、目标、构建配置和链接器内存报告。

## 端到端工作流程

典型测量流程从主机清单开始，随后选择工作负载并明确限制，最后生成包含校验和的结构化报告。只有在了解硬件、运行条件、构建配置和负载参数后，才应比较不同结果。使用 Embedded C 时，请在构建前检查所选目标和工具链；链接器内存报告反映当前构建，并不保证实体开发板上的行为。

## 架构与数据边界

C11 核心负责可移植的主机检查和受限测量逻辑。Workbench 是用户界面层，用于查看主机信息、启动受支持的工作负载以及管理 Embedded C 项目。报告采用带版本的 schema，便于下游消费者在处理前验证字段。只有在主机提供相应证据时才报告硬件能力；软件回退不会被称作真实 GPU。

### 报告契约的使用

`pytyliki.report.v1` JSON 格式是测量阶段与后续分析之间的边界。下游消费者在汇总或比较结果前，应检查 schema 版本、字段是否存在、单位和数据来源。应将主机上下文与负载配置一同保存。硬件字段缺失表示当前检查路径未能确认该能力；不得通过推测静默补全。

### 主机配置集成

Reaper 主机配置 work order 使用提供的主机证据，评估编译器和目标配置，并规划范围受限的测量负载。它是一项集成契约，不替代 Pytyliki 原生检查流程，也不保证所提目标在物理设备上真实可用。

## 构建与测试

需要 CMake 和 GCC、Clang 或 MSVC 等 C11 编译器。

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## 验证清单

- 从干净的 checkout 开始，并记录被测试的提交版本。
- 使用文档规定的编译器和选项配置构建。
- 运行完整测试命令，同时检查警告和退出状态。
- 在下游使用结构化报告前，检查内容并验证 schema。
- 只有记录输入和环境后，才重复执行测量。

## 测量质量与可复现性

使用可复现的负载、明确的限制和校验和，使测量结果可以被审查。主机清单与基准测试解释应分开：报告中出现某项 CPU 特性，并不证明当前进程能够启用它。每项结果都应保留构建配置。缺失的遥测数据应标记为不可用，不应用估算值填充 GPU、VRAM、温度或耗时字段。

## 状态与限制

Pytyliki Core 前端目前是受限的引导式解析器/类型检查器，并非完整的原生编译器或语言运行时。Embedded MMIO/DMA 示例属于测试模型；仓库不包含实体硬件编程器或特定开发板驱动。测量结果仅描述本次运行的主机和条件。软件测试成功并不能认证开发板、固件映像或设备驱动。

本 README 是项目入口，不取代详细的架构、安全、功能和发布文档。功能可用性取决于当前检出的版本及其依赖配置。在自动化或生产环境中依赖某项能力之前，请检查相关源文件和测试。

## 贡献指南

保持改动范围清晰，并遵守 C11 可移植性边界。每项行为修复都应添加回归测试，同时覆盖有效和拒绝的输入，并同步更新功能文档。不要提交绑定个人机器的报告、本地缓存、编译器二进制文件、凭据或私钥。变更说明应注明平台和编译器，并区分已验证行为与仍需目标硬件验证的工作。

## 文档与项目地图

[架构](docs/ARCHITECTURE.md) · [功能边界](docs/FEATURES.md) · [Embedded Workbench 指南](docs/EMBEDDED_WORKBENCH_V1.md) · [Reaper 主机配置集成](reaper-ops/host_profile.rpr) · [发行版本](https://github.com/Ivan-VHS/Pytyliki/releases) · [许可证](LICENSE) · [许可与协作](LICENSING_AND_COLLABORATION.md)

提交有效的问题报告时，请提供操作系统、编译器及版本、CMake generator、相关配置、确切命令、退出码和最小复现示例。公开分享报告前，请隐藏主机标识符和项目私有数据。

---

<p align="center"><sub>Pytyliki · Native C11 · Host inspection · Embedded C · Documentation available in four languages</sub></p>
