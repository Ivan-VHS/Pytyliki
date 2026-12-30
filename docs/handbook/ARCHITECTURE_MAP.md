# Архитектурная карта — Pytyliki

C11 toolkit for read-only processor diagnostics and repeatable bounded CPU, memory and numerical measurements.

Host inspection is read-only. Measurements are bounded and describe one machine/build/run; no clock, voltage, firmware, affinity or device tuning is implied.

| Область | Назначение |
|---|---|
| src/ | C11 implementation and native APIs. |
| desktop/ | Pytyliki Workbench desktop client. |
| tests/ | Regression tests and boundary cases. |
| conformance/ | Executable contract checks. |
| schemas/ | Versioned report and data contracts. |
| tools/ | Developer utilities. |
| scripts/ | Build and maintenance scripts. |
| docs/ | User guides, architecture and specifications. |

## Сквозной сценарий
Профиль хоста → ограниченный workload → статистика и checksum → версионированный отчёт → анализ результата.

## Правила расширения
- Измерительный контракт отделяй от отображения Workbench.
- Фиксируй параметры и характеристики среды для каждого сравнения.
- Не делай вывод о производительности по одному запуску.
- Межрепозиторные заимствования адаптируй к C11 API и границам этого проекта.
