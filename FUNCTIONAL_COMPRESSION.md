# Functional Compression Contract — Pytyliki

**Target:** Pytyliki processor and diagnostics toolkit  
**Status:** Target architecture added; implementation refactor remains gated on caller/dependency audit and parity tests.

Свести диагностику, аппаратные снимки и измерения к одной цепочке resolve/plan/execute/commit, сохранив C11 ядра и адаптеры как специализированные обработчики.

## Four public orchestration mechanisms

| Mechanism | Responsibility | Existing operation families absorbed |
|---|---|---|
| `resolve` | Проверить и канонизировать входные views, CPU/OS facts, QCS/AST, config и evidence snapshots; нормализовать типы, размеры и единицы. | view validation, processor discovery normalization, QCS parse, config validation, snapshot intake |
| `plan` | Собрать детерминированный measurement/diagnostic plan по capability profile, budget, cadence и ограничениям платформы. | budget allocation, capability selection, trace scheduling, measurement profile selection, adapter routing |
| `execute` | Выполнить ограниченные C11 операции над bounded views и запустить выбранные измерители/анализаторы через платформенные adapters. | memory views/arenas/pools, processor measurements, trace analysis, bounded algorithms, platform adapter calls |
| `commit` | Сериализовать единый результат: JSON/CLI output, trace/evidence, metrics и воспроизводимые параметры запуска. | result serialization, evidence emission, CLI report, telemetry, run receipt |

## Implementation owners

- `modules/`
- `adapters/`
- `automation/reaper/processor/`
- `frameworks/`
- `contracts/`
- `automation/reaper/`
- `examples/`
- `.architecture/`
- `native/`
- `integrations/reaper/`
- `cli/`
- `tools/`
- `tests/`
- `docs/`

## Non-negotiable guards

- Read-only discovery остаётся read-only; план измерения не выполняет изменение устройства.
- Сохраняются ABI, units, precision, ordering, source revision и deterministic seeds.
- C11 остаётся bounded core; UI и hosted adapters не становятся владельцами measurement semantics.
- Тонкие CLI и API aliases допустимы, но делегируют четырём механизмам.

## Migration order

1. Inventory exported functions and real call sites; separate wrappers, data/config and leaf algorithms.
2. Move repeated formats, presets, thresholds, units and profiles into typed registries.
3. Route public operations through the four mechanisms while keeping specialized handlers behind them.
4. Add old/new parity tests for normal, boundary, failure, determinism and compatibility cases.
5. Delete a duplicate public implementation only after proving it has no remaining callers and CI passes.

**Important:** This contract does not claim that the source-code migration is already complete. It defines the safe target and the exact migration gate; existing implementation files are intentionally untouched in this first commit.
