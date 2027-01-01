# Pytyliki — Sovereign Roadmap 2027.1

**Срез единого портфельного плана.** Самостоятельной дорожной картой этот файл не является.  
**Канонический источник:** [Ivan-VHS/Reaper / SOVEREIGN-ROADMAP.md](https://github.com/Ivan-VHS/Reaper/blob/main/SOVEREIGN-ROADMAP.md)  
**Машинный реестр:** [sovereign-roadmap.v1.json](https://github.com/Ivan-VHS/Reaper/blob/main/sovereign-roadmap.v1.json)  
**Локальная привязка:** sovereign-roadmap.binding.v1.json  
**Версия:** 2027.1 · **Репозиторий:** Ivan-VHS/Pytyliki

## Назначение и границы

**Роль:** C11 processor and systems workbench.  
**Фокус:** Read-only hardware discovery, bounded CPU/memory workloads, source inspection and native interfaces.

- Keep hardware discovery read-only by default.
- Use bounded inputs, memory, execution and output.
- Keep the project a C11 systems workbench; do not introduce a competing general-purpose language authority.
- Separate host fake-provider tests from real-hardware evidence.

## Порядок портфеля

- **S0:** единая инвентаризация, владение, binding и консолидация документов.
- **S1:** семантика и toolchain Reaper.
- **S2:** типизированные межрепозиторные контракты и безопасная автоматизация.
- **S3:** нативная система, hardware и evidence.
- **S4:** исследовательские и производственные workbenches.
- **S5:** игровой движок и игра-клиент.
- **S6:** релизы, совместимость и независимая проверка.

Локальный список ниже показывает только задачи-владельцы этого репозитория. Зависимости и статусы синхронизируются с каноническим JSON. Нельзя переупорядочивать задачи локально или считать зависимость выполненной без receipt.

## Задачи репозитория

### PYT-001 — Verify C11 read-only CPU and memory discovery
**Фаза:** S3 · **Статус:** planned  
**Зависимости:** нет  
**Приёмка:** host fake-provider tests and explicit unsupported hardware report

### PYT-002 — Harden bounded readers, arenas, checkpoints and malformed-input handling
**Фаза:** S3 · **Статус:** planned  
**Зависимости:** PYT-001  
**Приёмка:** overflow, boundary, fuzz and no-source-mutation tests

### PYT-003 — Close .ptl target profile, layout evaluator and x86_64 ELF relocatable output
**Фаза:** S3 · **Статус:** planned  
**Зависимости:** RPR-001, PYT-002  
**Приёмка:** reproducible ELF section/symbol/relocation and ABI fixtures

### PYT-004 — Emit versioned hardware measurement evidence for DAK/OPlague consumers
**Фаза:** S2 · **Статус:** planned  
**Зависимости:** PYT-001, PYT-002  
**Приёмка:** provenanced bounded evidence fixture; no privileged machine writes

## Критерий завершения

Статус **verified** допустим только при наличии результата реализации на точном commit, свежих успешных обязательных checks и artifact/test evidence с SHA-256. Отсутствующие или устаревшие данные не являются PASS.

## Исполнение

Reaper формирует порядок и проверяет условия. Реализация производится в этом репозитории его нативными инструментами и языками. До прохождения S2 удалённое автономное изменение репозитория запрещено; локальные изменения — только на чистой topic branch с явным подтверждением, ограниченными путями и восстановлением.
