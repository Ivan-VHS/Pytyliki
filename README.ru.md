![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<p align="center"><img src="assets/readme/dashboard.svg" alt="Обзор проекта Pytyliki" width="100%"></p>

> Локальная рабочая станция на C11 для обнаружения характеристик процессора, ограниченных измерений, статической диагностики исходников и версионированного native-взаимодействия.

**Сведения о проекте:** разработка · версия CMake-проекта 0.8.0 · ядро C11 · графический интерфейс Windows · ядро и CLI для Windows/Linux · MIT · **Документация проверена:** 2026-11-27 UTC

<p align="center"><img src="assets/readme/dashboard.svg" alt="Обзор Pytyliki" width="100%"></p>
<p align="center"><a href="assets/screenshots/pytyliki-workstation.png"><img src="assets/screenshots/pytyliki-workstation.png" alt="Рабочая станция Pytyliki в Windows" width="100%"></a></p>

## Назначение и область проекта

**Границы:** инвентаризация процессора и файлов, локальный анализ с заданными лимитами и диагностические отчёты. Сбор аппаратных данных выполняется только на чтение. Отдельная обратимая affinity-аренда может сузить маску только текущего worker Pytyliki до процессора, уже разрешённого ОС; глобальное планирование, online/offline CPU, частоты, напряжение и прошивка не меняются.

Обнаружение оборудования не меняет планирование CPU, affinity, напряжение, частоту, прошивку, драйверы или настройки устройств. Результаты бенчмарков описывают конкретный локальный запуск, а не универсальный рейтинг производительности.

- Топология CPU, ISA и память; ограниченные измерения CPU/памяти и примеры распределения нагрузки.
- Анализ периодичности сбоев потоков и ограниченные планы восстановления для потоков под управлением приложения.
- Read-only адаптеры Windows WHEA и Linux EDAC с SHA-256 журналом доказательств.
- Обратимая affinity-аренда текущего worker и Swift/TypeScript потребители отчётов.
- Импорт и анализ профилей, folded stacks и SVG flamegraphs.
- Диагностика исходников, синтаксический анализ QCS и справочные оценки FLASH/SRAM для MCU.
- Версионированный C ABI и структурированные отчёты с происхождением данных и ограничениями.

Подробнее: [Возможности](docs/FEATURES.md) · [Архитектура](docs/ARCHITECTURE.md) · [Статистика бенчмарков](docs/BENCHMARK_STATISTICS.md) · [Embedded C](docs/EMBEDDED_C.md) · [QCS](docs/QCS_NATIVE.md) · [Восстановление процессорных потоков](docs/PROCESSOR_THREAD_RECOVERY.md) · [Платформенные адаптеры](docs/PLATFORM_ADAPTERS.md).

- **Робототехника Reaper:** тринадцать детерминированных групп операций для датчиков, геометрии, кинематики, траекторий, ограничений приводов, PID, синхронизации осей, контроля безопасности, кадров протокола и симуляции. Регистровый банк остаётся внутрипроцессным симулятором и не обращается к физическому MMIO.

Требуются CMake 3.16+, компилятор C11 (MSVC, GCC или Clang) и Git. WHEA-адаптер доступен в Windows; Linux EDAC собирается опционально с Rust stable/Cargo. Swift и Node.js 22 нужны только для отдельных потребителей доказательств.

## Сборка и проверка

Требуются CMake 3.16+, компилятор C11 (MSVC, GCC или Clang) и Git. Win32 GUI собирается в Windows. Python необязателен и применяется для дополнительных проверок контрактов репозитория; он не является средой выполнения C11-ядра.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

Полезные первые запуски в Linux:

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
~~~

В Windows используйте соответствующий исполняемый файл в каталоге выбранной конфигурации CMake, например `build/Release/pytyliki.exe`.

Для GCC/Clang можно включить AddressSanitizer и UndefinedBehaviorSanitizer параметром `-DPYTYLIKI_ENABLE_SANITIZERS=ON`.

## Интерфейсы и экосистема

| Интерфейс | Роль | Граница |
|---|---|---|
| `pytyliki.c-abi.v1` | Native API метрик | Явный путь к библиотеке; буферы принадлежат вызывающей стороне |
| `octa.pyramid.peer-mesh.v1` | Контракт взаимодействия | Версионированные метаданные и явные запросы |
| Reaper | Необязательный потребитель метрик | Native FFI включается явно и требует доверенной ABI-совместимой библиотеки |
| OPlague | Необязательный потребитель метрик | Явный выбор доверенной библиотеки; скрытая загрузка запрещена |

Интеграции не предоставляют аппаратных привилегий и не расширяют read-only-границы обнаружения оборудования.

## Документация

- [Обзор возможностей](docs/FEATURES.md) · [Архитектура](docs/ARCHITECTURE.md)
- [Статистика бенчмарков](docs/BENCHMARK_STATISTICS.md) · [Справочная Embedded C-среда](docs/EMBEDDED_C.md)
- [Нативная проверка QCS](docs/QCS_NATIVE.md) · [Индекс документации](docs/README.md) · [Робототехника Reaper](docs/REAPER_ROBOTICS.md)
- [Процесс релиза](docs/RELEASE.md) · [Формат отчётов](docs/REPORT_ENVELOPE.md)
- [Интеграция с Reaper](docs/REAPER_INTEGRATION.md) · [Общие стандарты экосистемы](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md)

## Безопасность и вклад в проект

Считайте импортированные профили и исходники недоверенными данными. Сохраняйте ограниченность и детерминированность анализа. Не добавляйте скрытую сетевую активность, привилегированные изменения оборудования, автоматическую установку инструментов или запись в прошивку/устройства.

Перед предложением изменений прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Сообщения об уязвимостях направляйте согласно [SECURITY.md](SECURITY.md). Репозиторий распространяется по лицензии [MIT](LICENSE).

---
<p align="center"><sub>Pytyliki · проверка README 2026-11-27 UTC</sub></p>
