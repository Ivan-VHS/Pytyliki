# Pytyliki：C11 处理器系统工作台

<p align="center"><strong>面向主机检测、限定范围性能测量与嵌入式 C 工作流的原生 C11 工作台。</strong></p>
<!-- README_LANGUAGE_SWITCHER -->
<p align="center">[English](README.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md) · [Українська](README.uk.md)</p>
<!-- /README_LANGUAGE_SWITCHER -->

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · **简体中文**

## 功能

- 只读检测 CPU、内存和当前可用的指令集，不修改主机配置。
- 执行有界的 CPU、内存和矩阵工作负载，用于本地硬件性能对比。
- 对受支持的源文件进行静态诊断；诊断过程不会执行或改写源代码。
- 提供有界内存 arena、检查点和固定大小块内存池。
- 为显式配置的集成提供带版本的原生 C ABI。
- 包含处理器、嵌入式系统和硬件语言参考工作台。

## 技术与平台

原生核心使用 C11 和 CMake。辅助工具使用 Python 3；Reaper 集成需要显式配置且为可选项。项目面向 Windows 和 Linux，桌面工作台主要面向 Windows。

## 构建

需要 CMake 3.16 或更高版本，以及 C11 编译器。

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

可选的 Rust EDAC 和 Reaper 集成由 CMake 选项控制，标准原生构建不依赖它们。

## 范围与限制

处理器发现和测量仅用于观察。控制策略库负责验证有界计划和准入规则；它不会自行更改 CPU 拓扑、亲和性或主机特权设置。嵌入式配置是参考模型，不是实体设备编程器或固件烧录工具。

## 文档

- [快速入门](GETTING_STARTED.md)
- [项目契约](docs/UNIFIED_PROJECT_CONTRACT.md)
- [架构](ARCHITECTURE.md)

## 参与和许可证

请参阅 [CONTRIBUTING.md](CONTRIBUTING.md) 与 [SECURITY.md](SECURITY.md)。许可证条款见 [LICENSE](LICENSE)。
