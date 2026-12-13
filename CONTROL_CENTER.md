# Pytyliki — System Control Center

**Главное приложение-навигатор:** control-center/index.html

Навигация по Workbench, C11-ядру измерений, процессорным профилям и доказательным отчётам. Аппаратный доступ остаётся диагностическим и read-only.

## Запуск
Из корня репозитория: python -m http.server 8080 --directory control-center
Откройте http://localhost:8080.

## Проверка
python control-center/validate.py

## Главное приложение
**Pytyliki Workbench** — desktop/pytyliki_desktop.py
Главное desktop-приложение над проверенным native CLI.

## Слои проекта
### Системные приложения
- **Native CLI** — `src/cli.c`: Командный интерфейс аппаратного профиля и измерений. [primary]
- **Benchmark CLI** — `src/benchstats_cli.c`: Интерфейс статистики результатов. [tool]

### Вспомогательные приложения
- **Benchmark Compare** — `scripts/compare_benchmarks.py`: Сравнение совместимых отчётов. [tool]
- **Security Audit** — `scripts/security_audit.py`: Проверка поверхности безопасности. [tool]
- **Fuzz Smoke** — `scripts/fuzz_smoke.py`: Быстрый запуск fuzz-проверок. [tool]

### Системы и подсистемы
- **Architecture Atlas** — `src/architecture_atlas.c`: Инвентаризация процессора и архитектурных фактов. [primary]
- **CPU Measurement Suite** — `src/cpu_suite.c`: Ограниченные измерительные нагрузки. [primary]
- **Evidence Record** — `src/evidence_record.c`: Фиксация условий и результатов запуска. [partial]

### Фреймворки и контракты
- **CMake Build** — `CMakeLists.txt`: Корневая сборочная конфигурация. [primary]
- **System Capabilities** — `.architecture/system-capabilities.v1.json`: Машиночитаемый контракт возможностей. [docs]
- **Conformance Suite** — `conformance`: Проверки реализованных контрактов. [partial]

### Графика и дизайн
- **IVHS Color System** — `design-system/ivhs-color-system-v1.css`: Общие цветовые токены Ivan-VHS. [primary]
- **Brand Hero** — `assets/brand/hero.svg`: Векторная графика продукта. [docs]
- **Ivan-VHS Mark** — `assets/ivan-vhs-brand.svg`: Общий брендовый знак. [docs]

### Остальные программные слои
- **Architecture Contracts** — `.architecture`: Границы модулей и системные правила. [docs]
- **Adapters** — `adapters`: Адаптерный слой внешних сред. [partial]
- **Tests** — `tests`: Автоматические проверки. [partial]
- **GitHub Actions** — `.github/workflows`: Сборка, безопасность и публикация. [tool]

## Definition of done
Наличие пути в каталоге не означает полной реализации. Готовность подтверждается только согласованными кодом, тестами, документацией, совместимостью и CI evidence. Host-приложения, прототипы и документационные контракты маркируются отдельно.

Визуальная оболочка использует общий Ivan-VHS язык: чёрная основа, белая типографика, жёлтые сигналы, системные шрифты, адаптивная сетка и reduced-motion support.
