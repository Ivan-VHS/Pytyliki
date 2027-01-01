<!-- Pytyliki README · 简体中文 · top-tier repository identity v1 -->
<!-- Pytyliki / editorial README identity 2027 -->
<div align="center">
<img src="docs/brand/readme-cover-2027.svg" alt="Pytyliki editorial identity cover" width="100%" />
<h1>Pytyliki — C11 处理器与系统工作台</h1>
<p><strong>用于硬件发现、受限负载测量和底层系统检查的原生工作台。</strong></p>
<p><a href="README.md">English</a> · <a href="README.uk.md">Українська</a> · <a href="README.ru.md">Русский</a> · <a href="README.zh-CN.md">简体中文</a></p>
</div>

## 项目概览

Pytyliki 是基于 C11 的系统工作台，提供只读处理器与内存信息发现、受控硬件测量、静态源码诊断以及有界内存实验。它让底层行为可检查，同时避免把检查操作变成主机管理。

## 核心能力

- 只读发现 CPU、内存及可用指令集能力。
- 通过有界 CPU、内存和矩阵负载进行本机硬件相关测量。
- 静态源码诊断，不执行也不改写被检查文件。
- 用于内存实验的有界 arena、检查点和固定块池。
- 面向显式配置原生集成的版本化 C ABI。

## 工作流程

发现硬件 → 检查能力 → 运行有界负载 → 查看诊断与测量 → 保存可复现记录。

## 快速开始

需要 CMake 3.16+ 和支持 C11 的编译器。支持 Windows 与 Linux 源码工作流；桌面工作台主要面向 Windows。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## 环境要求

**原生核心：** C11 · **构建：** CMake 3.16+ · **目标：** Windows 与 Linux（桌面工作台主要面向 Windows）

## 工程边界

基准结果取决于主机、编译器、构建参数和工作负载，不构成通用排名。源码检查不会执行被检查程序。Rust EDAC 和 Reaper 可选集成仅在配置时显式启用。

## 架构职责

C11 工作台负责底层硬件能力；Reaper 负责更高层工作流、策略、证据契约与自动化。

## 文档

文档与项目指南

- [Getting started](docs/GETTING_STARTED.md)
- [Architecture](docs/ARCHITECTURE_2.md)
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Security](docs/SECURITY.md)
- [Contributing](docs/CONTRIBUTING.md)
- [License](LICENSE)

## 构建与测试

配置、构建并运行原生测试套件：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## 参与贡献与许可

Contributions should follow [CONTRIBUTING.md](docs/CONTRIBUTING.md). Security reports belong under the process documented in [SECURITY.md](docs/SECURITY.md). The repository is distributed under the terms in [LICENSE](LICENSE).

---

<sub>Maintained by [Ivan-VHS](https://github.com/Ivan-VHS). Project visuals describe the workbench and its documented workflows; measurements remain hardware-dependent.</sub>

## 视觉识别与证据

封面属于品牌编辑视觉，并非产品界面截图。架构图和流程图会明确标注为示意图。只有在记录了具体构建版本、提交、平台和采集环境后，才会发布真实运行截图；概念图不会冒充运行证据。

---

> 见微知著，循证而行。
