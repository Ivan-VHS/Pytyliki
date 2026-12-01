# Pytyliki

**看清你的机器。精准测量。让每一项结果都可解释。**

Pytyliki 是一款基于精简 C11 核心的本地处理器系统工作站。它将硬件信息发现、可重复的 CPU 与内存测量、源码诊断和数值工具整合到一个清晰的工作环境中，让你不再停留于规格表，而是直接研究手中这台机器的真实证据。

从指令集可用性到受限矩阵负载，Pytyliki 将底层系统细节转化为可检查、可比较、可供其他工具使用的结构化结果。


## 🧸 儿童小课堂

**这是什么？** Pytyliki 是一个谨慎的小助手：它读取电脑的处理器和内存信息，再运行范围有限的小测试。

**怎样开始？** 先看上面的 **Build and verify**。第一次构建时请让成年人或维护者帮忙，只使用文档列出的命令。

**请记住：** 它负责观察和测量，不会更改 CPU 设置、安装驱动、刷写固件或重新配置设备。一次基准测试只是一次小测试，不代表所有电脑的表现。

**小词典：** CPU = 电脑的计算器；RAM = 临时工作桌；只读 = 只看，不改。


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

**环境要求：** CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。Win32 桌面程序在 Windows 上构建；核心与 CLI 支持 Windows 和 Linux。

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
~~~

GCC 和 Clang 可通过 -DPYTYLIKI_ENABLE_SANITIZERS=ON 启用 AddressSanitizer 与 UndefinedBehaviorSanitizer。

## 深入探索工具集

[功能概览](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md) · [基准统计](docs/BENCHMARK_STATISTICS.md) · [Embedded C 工作台](docs/EMBEDDED_C.md) · [QCS 检查](docs/QCS_NATIVE.md) · [文档索引](docs/README.md)

原生集成请参阅 [Reaper 集成](docs/REAPER_INTEGRATION.md)、[报告封装格式](docs/REPORT_ENVELOPE.md)和[底层工程规则](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md)。

## 工程原则

本地优先。资源有界。每个硬件边界都显式可见。不进行隐藏网络活动、自动安装工具、特权设备修改或固件写入。

提交修改前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全问题请按 [SECURITY.md](SECURITY.md) 报告。项目采用 [MIT License](LICENSE)。
