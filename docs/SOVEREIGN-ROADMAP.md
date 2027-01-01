# Pytyliki — Sovereign Roadmap 2027.1

**Локальный срез единого портфельного плана.** Не является самостоятельной дорожной картой.  
**Канонический источник:** [Ivan-VHS/Reaper/SOVEREIGN-ROADMAP.md](https://github.com/Ivan-VHS/Reaper/blob/main/SOVEREIGN-ROADMAP.md)  
**Машинный реестр:** [sovereign-roadmap.v1.json](https://github.com/Ivan-VHS/Reaper/blob/main/sovereign-roadmap.v1.json)  
**Локальная привязка:** [sovereign-roadmap.binding.v1.json](sovereign-roadmap.binding.v1.json)  
**Версия:** 2027.1 · **Репозиторий:** Ivan-VHS/Pytyliki  
**Сгенерировано из SHA:** `cb5c60fa3ab946dc2e64e5469577fb77295b810a`

## Роль и границы

**Роль:** C11 processor and systems workbench.  
**Фокус:** Read-only hardware discovery, bounded CPU/memory workloads, source inspection and native interfaces.

- Keep hardware discovery read-only by default.
- Use bounded inputs, memory, execution and output.
- Keep the project a C11 systems workbench; do not introduce a competing general-purpose language authority.
- Separate host fake-provider tests from real-hardware evidence.

## Единый порядок фаз

S0 — инвентаризация и консолидация → S1 — семантика и toolchain Reaper → S2 — межрепозиторные контракты и безопасная автоматизация → S3 — нативная система и hardware evidence → S4 — исследования и workbenches → S5 — движок и игра-клиент → S6 — релизы и независимая проверка.

Портфельный приоритет, зависимости и статус определяются только каноническим реестром Reaper. Локальный список ниже — фильтр задач с владельцем `pytyliki`.

## Задачи этого репозитория

### PYT-001 — Verify C11 read-only CPU and memory discovery
**Фаза:** S3 · **Статус:** planned · **Риск:** medium  
**Зависимости:** нет  
**Критерий приёмки:** host fake-provider tests and explicit unsupported hardware report

### PYT-002 — Harden bounded readers, arenas, checkpoints and malformed-input handling
**Фаза:** S3 · **Статус:** planned · **Риск:** medium  
**Зависимости:** PYT-001  
**Критерий приёмки:** overflow, boundary, fuzz and no-source-mutation tests

### PYT-003 — Close .ptl target profile, layout evaluator and x86_64 ELF relocatable output
**Фаза:** S3 · **Статус:** planned · **Риск:** medium  
**Зависимости:** RPR-001, PYT-002  
**Критерий приёмки:** reproducible ELF section/symbol/relocation and ABI fixtures

### PYT-004 — Emit versioned hardware measurement evidence for DAK/OPlague consumers
**Фаза:** S2 · **Статус:** planned · **Риск:** medium  
**Зависимости:** PYT-001, PYT-002  
**Критерий приёмки:** provenanced bounded evidence fixture; no privileged machine writes

## Условия завершения

Задача получает статус **verified** только при наличии реализации на точном commit, свежих успешных обязательных checks и artifact/test evidence с SHA-256. Неизвестные, пропущенные или устаревшие проверки не считаются PASS. Технические спецификации и evidence-файлы остаются подчинёнными источниками; их наличие само по себе не означает выполнения задачи.

Изменение портфельного объёма, фаз, зависимостей и приоритетов производится в Reaper. До прохождения S2 удалённый автономный apply закрыт; локальные правки — только на чистой topic branch, с разрешёнными путями, явным одобрением и обратимым изменением.
