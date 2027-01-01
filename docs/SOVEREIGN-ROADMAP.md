# Pytyliki — Sovereign Roadmap 2027.1

**Локальный срез единого портфельного плана; не самостоятельная дорожная карта.**  
Канонический источник: [Reaper / SOVEREIGN-ROADMAP.md](https://github.com/Ivan-VHS/Reaper/blob/main/SOVEREIGN-ROADMAP.md)  
Машинный реестр: [sovereign-roadmap.v1.json](https://github.com/Ivan-VHS/Reaper/blob/main/sovereign-roadmap.v1.json)  
Локальная привязка: [sovereign-roadmap.binding.v1.json](sovereign-roadmap.binding.v1.json)  
Репозиторий: Ivan-VHS/Pytyliki · SHA источника `c34b5f187a8f27f731089bf490698934e52e8b80`

## Роль и границы

**C11 processor and systems workbench**  
Read-only hardware discovery, bounded CPU/memory workloads, source inspection and native interfaces.

- Keep hardware discovery read-only by default.
- Use bounded inputs, memory, execution and output.
- Keep the project a C11 systems workbench; do not introduce a competing general-purpose language authority.
- Separate host fake-provider tests from real-hardware evidence.

## Единый порядок фаз

S0 — инвентаризация → S1 — Reaper semantics/toolchain → S2 — безопасная автоматизация и SVG quality gate → S3 — OS/hardware evidence → S4 — research/workbenches → S5 — game engine/game → S6 — releases/independent verification.

## Задачи владельца

### PYT-001 — Verify C11 read-only CPU and memory discovery
**Фаза:** S3 · **Статус:** planned · **Риск:** medium  
**Зависимости:** нет  
**Приёмка:** host fake-provider tests and explicit unsupported hardware report

### PYT-002 — Harden bounded readers, arenas, checkpoints and malformed-input handling
**Фаза:** S3 · **Статус:** planned · **Риск:** medium  
**Зависимости:** PYT-001  
**Приёмка:** overflow, boundary, fuzz and no-source-mutation tests

### PYT-003 — Close .ptl target profile, layout evaluator and x86_64 ELF relocatable output
**Фаза:** S3 · **Статус:** planned · **Риск:** medium  
**Зависимости:** RPR-001, PYT-002  
**Приёмка:** reproducible ELF section/symbol/relocation and ABI fixtures

### PYT-004 — Emit versioned hardware measurement evidence for DAK/OPlague consumers
**Фаза:** S2 · **Статус:** planned · **Риск:** medium  
**Зависимости:** PYT-001, PYT-002  
**Приёмка:** provenanced bounded evidence fixture; no privileged machine writes

## Глобальное правило SVG

Каждый SVG во всех репозиториях должен быть не менее 209920 байт (205 × 1024). Файл остаётся валидным, визуальный результат и доступность сохраняются; увеличивать размер бессмысленным padding запрещено. Проверку и критерии ведёт RPR-014 в каноническом реестре.

## Завершение

verified требует реализации на точном commit, свежих обязательных checks и artifact/test evidence с SHA-256. Отсутствующие, пропущенные или устаревшие проверки не считаются PASS. Приоритеты, зависимости и статус меняются только в каноническом реестре Reaper.
