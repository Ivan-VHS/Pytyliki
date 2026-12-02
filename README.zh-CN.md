![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

# Pytyliki

**了解你的机器。测量它。保留证据。**

Pytyliki 是一个以本地优先为原则、基于原生 C11 核心的处理器系统工作站。它可发现 CPU 拓扑与可用指令集，执行有界 CPU 和内存负载，提供内存与数值原语，并在不执行被检查程序的前提下分析源码结构。

**适合：** 需要测量特定机器、而非追逐通用 benchmark 排名的系统开发者、性能工程师和技术实验室。

**核心流程：** `观察 → 测量 → 解释`

[快速开始](docs/ONBOARDING.md) · [功能矩阵](docs/FEATURES.md) · [架构](docs/ARCHITECTURE.md) · [信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [文档索引](docs/README.md)

[English](README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md)

---

## 可以做什么

- **识别处理器。** 查看 CPU 型号、厂商、逻辑拓扑、内存总量和报告的 ISA 能力。
- **检查可用向量状态。** AVX 系列报告会考虑由操作系统管理的 XCR0 状态；能力检测本身不会执行 SIMD 指令。
- **运行有界负载。** 执行 CPU、内存和矩阵测试，提供重复次数、独立预热、校验和与完整性标记。
- **安全检查源码。** 运行静态诊断和 QCS 语法检查，不执行或改写被检查程序。
- **使用原生基础组件。** 操作类型化内存视图、有界 arena、内存池和数值原语。
- **执行 Kaskad K3 运算。** 使用独立的 `pytyliki-k3` 程序处理严格 radix-1000 语法，并在 `int64` 范围内执行可检查的精确整数运算。
- **交换证据。** 输出版本化 JSON 报告，并通过显式 C ABI 与调用方拥有的缓冲区集成。

## 实现状态

| 领域 | 状态 | 边界 |
|---|---|---|
| C11 处理器发现、有界 CPU/内存基准、内存与数值原语、静态诊断、版本化 C ABI | `DONE` | 本地检查与调用方持有缓冲区的原生互操作 |
| Embedded workbench 和 20 项底层硬件框架契约 | `PARTIAL` | C11 参考契约与 fake/test backend |
| Kaskad K3 原生整数核心与 CLI | `IMPLEMENTED` | 严格语法和 signed `int64` 范围内的精确 checked 运算；不支持任意精度 |
| 离线音频分析 | `PARTIAL` | 只读分析内存中的 mono/stereo float 缓冲区 |
| 物理 MMIO/DMA、特权目标执行、固件编程和 Pytyliki 源码编译器 | 尚未交付 | 不能从参考契约的存在推断已实现 |

契约或目录不是实现证据。硬件框架不等同于真实驱动栈。离线音频分析不是 WAV 处理器、效果器、合成器或实时引擎。详见[功能矩阵](docs/FEATURES.md)和[工程门槛](docs/ENGINEERING.md)。

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## 快速开始

要求：CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）和 Git。

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
```

### Windows (MSVC)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
```

Windows 原生工作站请参阅[入门指南](docs/ONBOARDING.md)。GUI 仅支持 Windows；项目 CI 在 Linux 和 Windows 上构建并测试 C11 核心与 CLI。此 README 不宣称 ARM64 认证。

## 信任模型

- **只读发现。** 配置分析不会修改 CPU 寄存器、亲和性、调度、电压、频率或设备设置。
- **不操作驱动或固件。** Pytyliki 不安装、更新或重新配置驱动，也不刷写固件。
- **默认本地运行。** 核心诊断不会自动发送遥测数据。
- **设计上有界。** 负载与内存操作具有明确的输入、迭代或容量限制。
- **证据优先于排名。** 结果描述特定条件下的特定机器。温度、电源策略和后台活动都会影响测量。

## 常见问题

**Pytyliki 会优化或重新配置我的 PC 吗？** 不会。硬件发现是只读的；benchmark 只测量有界负载。

**基准结果是通用的吗？** 不是。结果对应特定机器和运行条件。校验和与完整性标记有助于解释结果，但没有受控方法就不能直接比较不同系统。

**Pytyliki 是编程语言或 Reaper 的替代品吗？** 不是。它是原生 C11 系统工作站和集成接口，并非第二门通用语言。

## 文档与贡献

从[入门指南](docs/ONBOARDING.md)开始，然后查看 [benchmark 统计](docs/BENCHMARK_STATISTICS.md)、[Embedded C workbench](docs/EMBEDDED_C.md)、[QCS 检查](docs/QCS_NATIVE.md)和 [Reaper 集成](docs/REAPER_INTEGRATION.md)。

K3 原生模块改编自 Kaskad 数学语义，并单独保留 Apache-2.0 许可；详见 [K3 实现边界](docs/KASKAD_K3_BOUNDED_NATIVE_V1.md) 和[第三方材料声明](THIRD_PARTY_NOTICES.md)。Pytyliki 其余部分使用 [MIT License](LICENSE)。

贡献前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。安全漏洞请通过 [SECURITY.md](SECURITY.md) 报告。

**工作原则：** 本地优先、设计有界、每个硬件边界都明确。
