# Pytyliki

<!-- README_LANGUAGE_SWITCHER -->
**Языки:** [English](README.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md) · [Українська](README.uk.md)
<!-- /README_LANGUAGE_SWITCHER -->
> Карта проектов: [единый каталог проектов Ivan-VHS](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_INDEX.md).

> **Product system:** [PRODUCT_SYSTEM.md](PRODUCT_SYSTEM.md)

**Главный центр приложения:** [Control Center](control-center/) · [Карта системы](CONTROL_CENTER.md).


![Pytyliki unified UI/UX hero](docs/uiux/hero.svg)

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
