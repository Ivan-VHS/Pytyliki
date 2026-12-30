# Pytyliki：C11 处理器系统工作台

<p align="center"><strong>C11 主机情报 / EMBEDDED WORKBENCH</strong></p>
<p align="center">[English (US)](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)</p>
<p align="center"><sub>SOVEREIGN EDITION 2027 · PYTYLIKI</sub></p>

## 1. 🜏 本体契约

Pytyliki 是本地机器的证据工具：检查主机实际公开的能力，只测量有界工作负载，并保留每项结果的环境条件。

## 2. ⚔️ 主权宣言

检查和核心负载面向本地执行。文档所述核心路径不要求云账户或遥测服务。Windows Workbench 与 Embedded C 仍依赖主机系统及用户安装的工具链。这是受控本地化，不是零依赖宣言。

## 3. 🩸 血契规范

- 绝不把 CPU 软件回退称为实体 GPU 执行。
- 明确限制基准负载并保留结果校验和。
- 结构化报告使用 `pytyliki.report.v1`。
- 区分主机报告的能力与实际测得的性能。
- 不把一台机器的结果推广到其他机器。

## 4. 🔮 Ω 阶段路线图

当前：主机清单和有界工作负载。下一阶段：更严格的证据包和目标配置。Ω：建立可移植、可复核、可比较的主机能力记录，并保留来源；硬件结论必须经过真实设备验证。

## 5. ⚙️ 自举链

可移植核心由 CMake 配置并使用用户提供的 C11 工具链编译。Windows Workbench 和 Embedded C 是独立的主机侧界面。不宣称自举编译器或零依赖独立二进制。

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## 6. 🛡️ 威胁模型矩阵

| 威胁面 | 控制 / 响应 | 边界 |
|---|---|---|
| 无界基准输入 | 执行前验证参数并限制负载规模。 | 结论仅适用于实际测量的工作负载。 |
| 夸大主机能力 | 分别记录能力证据及其来源。 | 主机报告的 ISA 不保证每个进程都能使用。 |
| 报告 schema 漂移 | 使用版本化 `pytyliki.report.v1` 契约。 | 消费者必须拒绝不支持的版本。 |

## 7. 📐 一致性向量

一致性路径包括 CMake、CTest、主机检查 fixture、有界负载验证和报告 schema 检查。没有对应 CI run 时，不宣称固定通过率。

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
python -m pytest
~~~

以下命令定义可复现的验证路径，并非对通用通过率的承诺。当前状态应以对应 commit 的 CI workflow run 为准。

## 8. 🗣️ 错误方言

诊断界面保留命令上下文，以及项目实际定义的 `PYT-E` 系列稳定标识。保留原始代码和可操作细节；不能仅凭编号猜测错误含义。

保留子系统、操作、输入上下文、原生错误详情和可执行的恢复建议。仅在项目实际定义稳定数字代码时才使用；本文不会虚构错误代码体系。

## 9. 🧬 ABI / 类型代数

报告边界为版本化 JSON `pytyliki.report.v1`。Embedded C 目标配置和链接器内存报告与主机清单分离。测量包含单位和来源；未知硬件事实保持未知。

## 10. ⏳ 时间锚点

- **Anchor date:** 2026-12-28
- **Baseline commit:** `1a88700fbced15a7c7a20150b46d43e31b5280d5`
- **Git tree object:** `3796c0c0836cdaa2d05530d84895712195ca48da`
- **Digest semantics:** native Git object ID; not relabelled as SHA-3 or a release signature.

下方的 commit 和 Git tree ID 标识本次 README 改版所依据的精确仓库快照。它们是原生 Git 对象标识，不是虚构的 SHA-3 摘要，也不代表已签名发行版。

## 11. 🎭 美学原型

Dark Architect / Instrument Panel：石墨表面、严格对齐、紧凑技术字体、克制的信号强调，不显示虚构遥测。README 采用 Sovereign 编辑风格；Workbench 保留自身配色。

## 12. 🔄 生态共生

Pytyliki 为 Reaper 提供 Embedded C host profile 证据。DIND 等消费者可读取版本化报告，但不会因此变成云端基准服务。

## 13. 🪦 反模式墓园

不伪造 GPU 遥测。不发布通用性能排名。不接受无界负载。不宣称 Core frontend 已是生产级原生编译器。不进行隐式网络上传。

## 14. 📜 许可证即契约

MIT License。按实际 MIT 条款使用、修改和再分发；保留版权和许可证声明。本 README 不增加额外限制，也不替代第三方声明。

## 15. ✍️ 作者签名

仓库所有者 / 维护者标识：`Ivan-VHS`。本 README 不声明个人 GPG 指纹。请通过 GitHub commit 验证元数据核验提交签名。

**Maintainer seal:** Ivan-VHS · **Repository:** Pytyliki · **Edition:** Sovereign 2027

---

<p align="center"><sub>Cold clarity. Explicit boundaries. Verifiable claims. No decorative promises.</sub></p>
