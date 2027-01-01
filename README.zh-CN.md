<!-- Pytyliki README · 简体中文 · maintained by Ivan-VHS -->
<div align="center">
<img src="assets/readme/hero-banner-dark.svg" alt="Pytyliki 系统工作台主视觉" width="100%" />
<img src="assets/readme/dashboard.svg" alt="Pytyliki 仪表盘视觉" width="49%" />
<img src="assets/readme/workflow.svg" alt="Pytyliki 工作流程视觉" width="49%" />

# Pytyliki — C11 处理器与系统工作台

**检查硬件、测量受控负载，并理解底层系统。**

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<img src="https://img.shields.io/badge/C11-native_core-171717?style=for-the-badge" alt="C11 native core" />
<img src="https://img.shields.io/badge/CMake-3.16%2B-f0c94a?style=for-the-badge" alt="CMake 3.16+" />
<img src="https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux-171717?style=for-the-badge" alt="Windows and Linux" />
<img src="https://img.shields.io/badge/README-4_languages-f0c94a?style=for-the-badge" alt="Four languages" />
</div>

Pytyliki 是一套原生系统工作台，用于处理器信息探测、受控硬件基准测试、源代码诊断以及底层内存工具。其 C11 核心面向只读检查与受控实验，而不是主机管理。

## 核心能力

- 只读探测 CPU、内存和可用指令集能力。
- 运行受限的 CPU、内存和矩阵负载，进行依赖硬件条件的本地对比。
- 对受检源文件执行静态诊断，不运行或改写文件。
- 提供有界内存 arena、检查点和固定块内存池。
- 通过版本化 C ABI 接入显式配置的原生集成。

## 工作流程

`探测 → 检查 → 运行受限负载 → 查看诊断与测量结果 → 保存可复现记录。`

## 技术栈

| Area | Details |
|---|---|
| 原生核心 | C11 |
| 构建系统 | CMake 3.16+ |
| 应用逻辑与仓库工具 | Reaper (.rpr) |
| 目标平台 | Windows 与 Linux；桌面工作台主要面向 Windows |
| 可选集成 | 通过 CMake 选项启用 Rust EDAC 与 Reaper |

## 构建与测试

要求：CMake 3.16+ 与支持 C11 的编译器。

**1. 配置**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
```

**2. 构建与测试**

```bash
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## 范围与安全

基准测试受边界限制且依赖具体硬件，结果不构成通用排名。源代码检查不会执行被检查的程序。可选集成默认关闭，只有在配置阶段显式启用才会参与构建。

## 文档

- [快速开始](GETTING_STARTED.md)
- [架构](ARCHITECTURE.md)
- [统一项目契约](docs/UNIFIED_PROJECT_CONTRACT.md)
- [安全](SECURITY.md)
- [参与贡献](CONTRIBUTING.md)

## 项目维护者

[ Ivan-VHS ](https://github.com/Ivan-VHS) · [许可证](LICENSE)

<sub>仓库视觉资料：工作台视图与已记录的原生工作流程。</sub>
