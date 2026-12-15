# Pytyliki

![Pytyliki — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** 本项目属于采用统一视觉外壳的工程作品集；Pytyliki 的产品身份、技术边界与实际成熟度仍为首要准则。[作品集品牌规范](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_BRAND_STANDARD_V1.md)。

**基于 C11 的处理器诊断与可重复测量工具集。**

Pytyliki 读取主机处理器能力，并运行有界 CPU、内存和数值工作负载。每次结果都附带机器配置、运行参数和校验信息。当前已验证的主要用户入口是命令行工具。

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## 能力与边界

| 子系统 | 当前职责 | 边界 |
|---|---|---|
| 处理器配置 | 处理器身份、逻辑拓扑、内存和 ISA 能力标记 | 只读主机信息 |
| 测量套件 | 有界 CPU、内存和数值负载 | 结果仅适用于记录的主机与运行 |
| 报告格式 | 版本化 pytyliki.report.v1 JSON | 测量证据，不是通用性能排名 |
| 内存原语 | 已检查的视图、切片、arena 和 pool | 显式边界 |
| 源码诊断 | 检查源码并报告诊断 | 不会暗中编译、执行或改写输入 |
| 嵌入式示例 | MCU、寄存器和 MMIO 契约 | fake/test 后端，不访问真实设备 |

处理器探测不会修改寄存器、频率、电压、亲和性、调度、固件或外设。MMIO 与 DMA 示例是测试模型。

仓库中保留 Win32 GUI 源码，但该 GUI 不属于已验证构建路径：src/win_gui.c 引用了当前不可用的 src/dsp.h 接口。已实现的离线 DSP 接口是 src/audio_dsp.h。不要将 GUI 源码描述为已发布的桌面应用。

## 构建与测试

需要 CMake 3.16+、C11 编译器和 Git。

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Windows/MSVC：

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## 运行诊断

Linux：

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
~~~

Windows：

~~~powershell
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --profile --suite --repeat 3 --json
~~~

文档化的 benchmark 流程将第一次重复作为预热。发布报告时应保留运行元数据与校验信息。

## 配置与文档

- PYTYLIKI_ENABLE_SANITIZERS：使用 GCC/Clang 启用 ASan 与 UBSan。
- PYTYLIKI_ENABLE_RUST_EDAC：可选的只读 Linux EDAC adapter。
- REAPER_SOURCE_DIR：为可选 PytyRe bridge 指定本地 Reaper checkout。

外部仓库不会自动下载；启用集成时必须明确提供可信的本地路径。

- [架构](docs/ARCHITECTURE.md)
- [功能矩阵](docs/FEATURES.md)
- [首次构建与结果解释](docs/ONBOARDING.md)
- [安全边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [文档索引](docs/README.md)
- [贡献指南](CONTRIBUTING.md)

许可证：[Apache-2.0](LICENSE)。

## 新手文档

- [入门指南](GETTING_STARTED.zh-CN.md)
- [FAQ](FAQ.zh-CN.md)
