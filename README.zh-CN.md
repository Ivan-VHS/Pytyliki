# Pytyliki — C11 处理器与系统工具工作台

> 面向系统开发者的原生工具集：处理器能力探测、受限硬件基准测试、源码诊断以及底层内存工具。

[English (US)](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · **简体中文**

Pytyliki 帮助系统开发者检查本机、测量指定工作负载并分析底层源码，同时明确区分“观察”与“修改系统”。原生核心使用 C11 编写，通过 CMake 构建；Python 用于辅助仓库工具。

## 核心能力

- **硬件探测：** 以只读方式获取 CPU、内存和可用指令集信息。
- **受限基准测试：** 运行 CPU、内存和矩阵工作负载，进行依赖具体硬件的本地比较。
- **源码检查：** 对受支持文件执行静态诊断，不运行或改写被检查的源码。
- **内存原语：** 提供有界内存 arena、检查点和固定块内存池。
- **原生集成：** 通过明确配置的集成使用版本化 C ABI。
- **参考工作台：** 提供处理器、嵌入式和硬件语言相关的参考模型。

## 技术栈与平台

| 领域 | 技术 |
|---|---|
| 原生核心 | C11 |
| 构建系统 | CMake 3.16+ |
| 辅助工具 | Python 3 |
| 可选集成 | 通过 CMake 选项启用 Rust EDAC 与 Reaper |
| 目标平台 | Windows、Linux；桌面工作台主要面向 Windows |

## 构建与测试

需要 CMake 3.16 或更新版本以及 C11 编译器。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

标准原生构建不依赖可选的 Rust EDAC 或 Reaper 集成。

## 范围与安全边界

Pytyliki 是观察和分析工具。硬件探测与基准测试不会更改 CPU 拓扑、设置 affinity，也不会应用需要特权的主机配置。策略库负责验证有界计划和准入规则，不会替主机执行这些计划。嵌入式配置属于参考模型，不是设备编程器或固件烧录工具。

## 文档

- [快速入门](GETTING_STARTED.md)
- [架构](ARCHITECTURE.md)
- [统一项目契约](docs/UNIFIED_PROJECT_CONTRACT.md)
- [贡献指南](CONTRIBUTING.md) · [安全政策](SECURITY.md) · [许可证](LICENSE)

## 搜索关键词

C11 系统编程 · 处理器探测 · CPU 能力检查 · 硬件基准测试 · 内存 arena · 固定块分配器 · 源码诊断 · 原生 C ABI · CMake 系统工具
