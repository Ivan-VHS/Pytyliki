# Pytyliki

<!-- README_LANGUAGE_SWITCHER -->
**Языки:** [English](README.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md) · [Українська](README.uk.md)
<!-- /README_LANGUAGE_SWITCHER -->
> Карта проектов: [единый каталог проектов Ivan-VHS](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_INDEX.md).

> **Product system:** [PRODUCT_SYSTEM.md](PRODUCT_SYSTEM.md)

**Главный центр приложения:** [Control Center](control-center/) · [Карта системы](CONTROL_CENTER.md).


![Pytyliki unified UI/UX hero](docs/uiux/hero.svg)

![Скриншот нативного Pytyliki Workbench](assets/screenshots/pytyliki-workstation.png)

> Превью текущего интерфейса Workbench.

**Единый UI/UX 2026:** общие компоненты, доступность и правила анимации; [спецификация UX из 50 шаблонов](docs/UTKA_UNIFIED_UI_UX_2026.md) (каталог дизайна, а не подтверждение реализации).


**Набор диагностики процессора и воспроизводимых измерений на C11.**

Pytyliki проверяет возможности процессора хоста и выполняет ограниченные CPU-, memory- и числовые нагрузки. Он фиксирует характеристики машины, параметры запуска и свидетельства результатов. Работать можно через нативный CLI или настольный интерфейс Pytyliki Workbench.

Pytyliki — локальная рабочая станция для исследования процессорных систем на основе нативного ядра C11. Она превращает обнаружение характеристик машины, ограниченные измерения и анализ исходного кода в структурированные результаты, которые можно повторить, сравнить и проверить.


## Настольное приложение

[**GitHub Releases — готовый Windows-пакет пока не опубликован**](https://github.com/Ivan-VHS/Pytyliki/releases)

Workflow `desktop-build.yml` настроен собирать настольную рабочую среду и её нативный CLI по тегам версий (`v*`). Проверенная 22.12.2026 страница Releases содержит только `preview-2026-12-04` без вложенных бинарных файлов, поэтому готовый Windows ZIP пока недоступен. Используйте сборку из исходников ниже. Поддерживаемый desktop-путь использует специализированный адаптер C11 для профиля процессора и ограниченных API измерений; несогласованный исторический CLI со всеми командами в него не включён.

Соберите нативную основу рабочей среды и запустите настольный интерфейс из исходников:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" --add-data "catalogs/workbench-capabilities.v1.json;catalogs" --add-data "tools/memory_insights.py;tools" desktop/pytyliki_desktop.py
~~~

## Возможности и ограничения

| Подсистема | Текущая ответственность | Граница |
|---|---|---|
| Профиль процессора | Идентификация, логическая топология, память и заявленные возможности ISA | Только чтение данных хоста |
| Наборы измерений | Ограниченные CPU-, memory- и числовые нагрузки | Результаты относятся к зафиксированному хосту и запуску |
| Формат отчёта | Версионированный JSON pytyliki.report.v1 | Запись доказательств, а не универсальный рейтинг |
| Примитивы памяти | Проверенные views, slices, arenas и pools | Явные границы и время жизни под контролем вызывающего кода |
| Диагностика исходников | Проверка исходного кода и отчёты диагностики | Не компилирует, не запускает и не переписывает входные данные скрытно |
| Встроенные примеры | Контракты MCU, регистров и MMIO | Тестовый backend; без доступа к физическим устройствам |

Обнаружение характеристик процессора не меняет регистры, частоты, напряжение, affinity, планирование, firmware или устройства. Встроенные примеры MMIO и DMA являются тестовыми моделями и не обращаются к физическому оборудованию.

Поддерживаемый Pytyliki Workbench расположен в desktop/pytyliki_desktop.py: он вызывает проверенный нативный CLI для просмотра процессора и ограниченных измерений и не выполняет настройку оборудования.

## Поток данных

~~~text
host processor
     |
     v
read-only profile
     |
     +----> bounded measurement suites
                    |
                    v
             statistics + checksums
                    |
                    v
             pytyliki.report.v1
~~~

Измерение является свидетельством для конкретного хоста, сборки, нагрузки и запуска. При сравнении результатов сохраняйте параметры повторов. Отчёт о возможностях ISA не доказывает, что каждая указанная инструкция была исполнена.

## Требования

- CMake версии 3.16 или новее.
- Компилятор C11: GCC, Clang или MSVC.
- Git.
- Python 3.10+ и Tkinter для настольной рабочей среды (Tkinter входит в стандартные дистрибутивы Python для Windows).
- Windows — текущая платформа для автономного desktop-пакета.

## Сборка поддерживаемой нативной рабочей среды

Windows с MSVC:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
.\build\Release\pytyliki-workbench-cli.exe --profile --json
.\build\Release\pytyliki-workbench-cli.exe --suite --repeat 3 --json
~~~

Linux с GCC или Clang:

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --target pytyliki-workbench-cli
./build/pytyliki-workbench-cli --profile --json
./build/pytyliki-workbench-cli --suite --repeat 3 --json
~~~

Отдельный исторический исполняемый файл со множеством команд (`src/cli.c`) сохранён для согласования API и не используется в desktop-релизе. Не применяйте его в качестве backend рабочей среды.

## Команды Workbench

- `--profile --json`: отчёт только для чтения об идентификации CPU, памяти и возможностях ISA.
- `--suite --repeat 1..10 --json`: один прогревочный проход, затем ограниченные CPU-, memory- и матричные измерения с контрольными суммами каждого запуска.
- JSON-вывод использует контейнер `pytyliki.report.v1`.


## Параметры сборки

| Параметр | По умолчанию | Назначение |
|---|---:|---|
| BUILD_TESTING | Настройка проекта | Настройка тестовых целей |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Включить ASan и UBSan для GCC или Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Включить дополнительный read-only адаптер Linux EDAC |
| REAPER_SOURCE_DIR | Пусто | Явный локальный checkout Reaper для дополнительного моста PytyRe |

Необязательные интеграции соседних проектов автоматически не загружаются. Для их включения укажите доверенный локальный путь к исходникам.

## Архитектура и документация

- [Архитектура](docs/ARCHITECTURE.md)
- [Матрица возможностей и границы реализации](docs/FEATURES.md)
- [Первая сборка и интерпретация результатов](docs/ONBOARDING.md)
- [Безопасность и границы доверия](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Индекс документации](docs/README.md)
- [Единый стандарт документации](docs/UNIFIED_DOCUMENTATION_STANDARD.md)
- [Управление документацией](docs/DOCUMENTATION_CONTROL.md)
- [Участие в разработке](CONTRIBUTING.md)

Pytyliki распространяется по лицензии [Apache-2.0](LICENSE).

## Общая визуальная система

Этот репозиторий использует [цветовую систему IVHS Triad 22](design-system/IVHS_COLOR_SYSTEM_V1.md). Проверьте канонический контракт из 22 цветовых токенов командой `python design-system/validate_palette.py`.


## Материалы для новых участников

- [Начало работы](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [Часто задаваемые вопросы](FAQ.md) — answers to common beginner questions and project boundaries.

## Языковой фронтенд Pytyliki Core

В репозитории появился первый ограниченный, function-first frontend исходного кода Pytyliki Core. Он проверяет явные сигнатуры функций, встроенные типы, эффекты, ациклические вызовы, порядок атомарных операций, константные битовые диапазоны и ограниченную генерацию данных на этапе компиляции.

Это bootstrap-парсер и type checker, **пока не нативный компилятор и не runtime**. Профиль аппаратной компоновки KREMNIY остаётся отдельной частью. См. [спецификацию Function-first Core v1](docs/PYTYLIKI_FUNCTION_FIRST_CORE_V1.md), [пример исходного кода](examples/function-first/core_primitives.ptl) и [границы зрелости языка](docs/FEATURES.md).

## Установка Workbench и пакетов

Из корня репозитория:

```sh
python .ivhs-package-manager/installer.py
python .ivhs-package-manager/installer.py list
python .ivhs-package-manager/installer.py install <package-id> --target ~/Applications/Pytyliki
python .ivhs-package-manager/installer.py verify --target ~/Applications/Pytyliki
```

Установщик размещает пакеты в `~/Applications/Pytyliki/<package-id>` и не запускает программы автоматически. Используй ID из вывода `list`. Подробности: [руководство установщика](.ivhs-package-manager/README.md) и [каталог пакетов](.ivhs-package-manager/catalog.json).

## Состав поставки и технические границы

| Поверхность | Доступный объём | Важная граница |
|---|---|---|
| C11 core и CLI | Инвентаризация процессора, ограниченные workloads, отчёты и native utilities | Измерения описывают одну машину и один запуск, а не универсальный рейтинг |
| Windows desktop | Нативная Win32 workstation | GUI работает только на Windows |
| Linux / Windows | Сборка и тестирование core/CLI | Другие CPU и ОС требуют отдельной проверки |
| Надёжность и размещение | Read-only evidence и явно запрашиваемое обратимое размещение текущего потока | Нет глобального отключения CPU и постоянной системной настройки |
| Embedded/hardware models | Типизированные контракты, оценки и fake/test backends | Нет физического MMIO/DMA backend, прошивальщика или установщика драйверов |
| Kaskad K3 calculator | Каноническое форматирование и проверенная signed arithmetic | Нативный калькулятор ограничен signed int64, не произвольной точностью |

Обнаружение процессора остаётся read-only. AETHER API добавляет read-only телеметрию питания хоста и явно включаемую affinity lease только для вызывающего потока. Он не меняет напряжение, частоту, firmware или состояние других процессов.

## AETHER-2X: питание хоста и affinity потока

Нативный срез включает общий telemetry ABI (`0x00040200`), read-only сбор данных о батарее/источнике питания и online CPU, ограниченные решения Eco/Survival/Quiet и обратимую affinity lease текущего потока.

```sh
pytyliki-aetherctl --snapshot --json
```

Контекст политики передаётся вызывающей стороной: недавнее взаимодействие, аудио/сеть, температура и прогноз простоя. Закрепление потока выполняется только по явному запросу: CPU выбирается из доверенных данных топологии, а lease восстанавливается в том же потоке.

## Единые профили сборки и тестирования

При CMake 3.20+ полный C11 Workbench и набор CTest используют согласованный preset:

```sh
cmake --preset release
cmake --build --preset release --parallel 2
ctest --preset release
```

Для AddressSanitizer и UndefinedBehaviorSanitizer под GCC/Clang используй preset `sanitized`. Прямые команды CMake остаются доступны для версий 3.16–3.19.

Windows / MSVC:

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

Linux / GCC или Clang:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Требуются CMake 3.16+, GCC/Clang/MSVC, Git; для desktop Workbench — Python 3.10+ и Tkinter. Windows является настроенной целью standalone desktop-пакета, но готовый Windows binary пока не опубликован в Releases.

## Интерпретация измерений

Результат benchmark относится к конкретной машине, сборке, конфигурации и моменту времени. Температура, энергополитика, фоновые процессы, давление на память и параметры нагрузки влияют на результат. Сравнивай совместимые запуски и сохраняй checksums и integrity flags.

- `--profile --json`: идентичность CPU, память и возможности ISA.
- `--suite --repeat 1..10 --json`: один прогрев, затем ограниченные CPU-, memory- и matrix-измерения.
- `--suite --repeat 1..10 --affinity-group N --affinity-cpu N --json`: запуск на CPU из разрешённого набора текущего потока с последующим восстановлением прежней affinity.
- JSON использует версионированный envelope `pytyliki.report.v1`.

## Проверка аппаратной платформы хоста

Сборка qualification tool:

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --target pytyliki-hardware-check
.\build\Release\pytyliki-hardware-check.exe --json
```

Linux:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel --target pytyliki-hardware-check
./build/pytyliki-hardware-check --json
```

По умолчанию выполняются 5 млн CPU-итераций, 8 MiB private heap и два прохода чтения/записи. Параметры меняются через `--iterations N`, `--memory-mib 1..64` и `--passes 1..32`. Необязательный `--pin-cpu N` меняет affinity только вызывающего потока и восстанавливает её до завершения. Это активная проверка нагрузки хоста, а не сертификация физических DIMM; она не обращается к MMIO, DMA, MSR, firmware или управлению напряжением/частотой.

## Параметры сборки и документация

| Параметр | По умолчанию | Назначение |
|---|---:|---|
| `BUILD_TESTING` | default проекта | Настройка тестовых targets |
| `PYTYLIKI_ENABLE_SANITIZERS` | `OFF` | ASan и UBSan для GCC/Clang |
| `PYTYLIKI_ENABLE_RUST_EDAC` | `OFF` | Необязательный read-only Linux EDAC adapter |
| `REAPER_SOURCE_DIR` | пусто | Локальный Reaper checkout для необязательного PytyRe bridge |

Документы: [архитектура](docs/ARCHITECTURE.md), [Embedded C Workbench v1](docs/EMBEDDED_WORKBENCH_V1.md), [аппаратная квалификация](docs/HARDWARE_QUALIFICATION_V1.md), [первый запуск](docs/ONBOARDING.md), [границы безопасности](docs/SECURITY_AND_TRUST_BOUNDARIES.md), [федеративный toolchain](docs/VHS_FEDERATED_TOOLCHAIN.md), [матрица функций](docs/FEATURES.md).

Pytyliki распространяется по [Apache-2.0](LICENSE). Перед изменением C ABI, измерений или benchmark-контрактов прочитай [CONTRIBUTING.md](CONTRIBUTING.md).
