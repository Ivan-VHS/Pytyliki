# Pytyliki — C11 处理器系统工作站与硬件诊断工具

Pytyliki 是面向开发者的 C11 工作站，用于检查计算机、测量有界工作负载并保存可重复的结果。它结合了原生核心与 CLI，可查看 CPU 拓扑、ISA、内存和数值诊断，并提供独立的 Windows 桌面界面。

## 深入了解你的系统

**观察 → 测量 → 解释。** Pytyliki 面向可重复的本地测量，而不是通用硬件排行榜。

- 读取处理器型号、逻辑拓扑、内存和可用 ISA。
- 执行带重复次数和 checksum 的有界 CPU、内存与数值工作负载。
- 输出供后续分析使用的 pytyliki.report.v1 JSON 报告。
- 检查源码与诊断信息，不会隐式启动外部工具。
- 提供可移植 C11 核心和 CLI；Win32 工作站是独立桌面目标。

## 为可控探索而设计

Pytyliki 对主机处理器和固件采用只读策略：

- 不更改 CPU 寄存器、affinity、调度、电压或频率。
- 不安装驱动、不刷写 firmware，也不修改设备设置。
- MMIO、寄存器和 DMA 示例使用 fake/test backend，不访问真实硬件。
- 结果取决于机器、构建、运行条件和负载，不构成实时保证或通用排名。
- 不声称已认证 ARM64 或未经验证的平台。

## 开始使用

**要求：** CMake 3.16+、C11 编译器（MSVC、GCC 或 Clang）以及 Git。

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
~~~

### Windows (MSVC)

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## 功能

- **CPU：** 处理器识别、拓扑、ISA 和操作系统 extended-state 检查。
- **Benchmarks：** 可重复测试、warm-up、checksums 和完整性报告。
- **Memory：** 有界分配和内存工作负载诊断。
- **Numerics：** 具有明确表示范围的算术工具。
- **Reports：** 带版本化 schema 的结构化 JSON envelope。
- **Developer tools：** 源码检查、诊断、trace 和硬件实验工作流。

## 构建与验证

在 GCC 或 Clang 上可通过 PYTYLIKI_ENABLE_SANITIZERS 选项启用 AddressSanitizer 和 UndefinedBehaviorSanitizer。上方 CI、native desktop 和 CodeQL 徽章链接到实时 Actions 结果。2026-12-08 最近一次检查中，C11 CI 和桌面构建失败，而 CodeQL 成功完成。Win32 截图工作流也在 GUI 构建步骤失败，因此上方保存的图像不是最新 capture。

## 深入探索工具集

- [入门指南](docs/ONBOARDING.md) · [功能矩阵](docs/FEATURES.md)
- [架构](docs/ARCHITECTURE.md) · [安全与信任边界](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Backend Runtime v1](docs/BACKEND_RUNTIME_V1.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md)
- [工程治理](docs/ENGINEERING_GOVERNANCE_V1.md) · [文档索引](docs/README.md)

## 工程原则

只测量工具确实能够观察到的内容。限制每一个工作负载。将运行条件和 checksums 与结果一同保存。区分模拟硬件契约与真实设备访问。

修改 C ABI、数值行为或 benchmark 契约前请阅读 [CONTRIBUTING.md](CONTRIBUTING.md)。Pytyliki 使用 [Apache-2.0](LICENSE) 许可证。