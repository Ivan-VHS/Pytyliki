# Pytyliki

**Набор средств диагностики процессора и повторяемых измерений на C11.**

Pytyliki проверяет возможности процессора хоста и выполняет ограниченные нагрузки CPU, памяти и численных вычислений. Для каждого результата сохраняются характеристики машины, параметры запуска и контрольные данные. Работать с инструментом можно через нативную CLI или настольный интерфейс Pytyliki Workbench.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## Настольное приложение

[**Скачать Pytyliki Workbench — Windows x64**](https://github.com/Ivan-VHS/Pytyliki/releases)

Портативный релиз включает настольное приложение и его нативный CLI-компонент. Теги версий v* запускают сборку ZIP-архива и прикрепляют его к GitHub Release. Поддерживаемый настольный интерфейс использует целевой адаптер C11 для профиля процессора и ограниченных измерений; историческая CLI с набором несогласованных команд в него не включена.

Соберите нативную часть Workbench и запустите интерфейс из исходников:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" desktop/pytyliki_desktop.py
~~~

## Возможности и ограничения

| Подсистема | Текущая ответственность | Граница |
|---|---|---|
| Профиль процессора | Идентификатор, логическая топология, память и заявленные ISA-возможности | Только чтение данных хоста |
| Наборы измерений | Ограниченные нагрузки CPU, памяти и численных вычислений | Результаты относятся к записанным машине и запуску |
| Формат отчёта | Версионированный JSON pytyliki.report.v1 | Свидетельство измерения, а не универсальный рейтинг |
| Примитивы памяти | Проверяемые представления, срезы, арены и пулы | Явные границы и время жизни под контролем вызывающего кода |
| Диагностика исходников | Анализирует исходный текст и выдаёт диагностику | Не компилирует, не запускает и скрытно не переписывает входные данные |
| Встроенные примеры | Контракты MCU, регистров и MMIO | Тестовый backend без доступа к физическому устройству |

Обнаружение процессора не меняет регистры, частоту, напряжение, привязку к ядрам, планирование, прошивку или устройства. Примеры MMIO и DMA являются тестовыми моделями и не обращаются к физическому оборудованию.

Исторический исходник src/win_gui.c исключён из сборки по умолчанию: он использует удалённый интерфейс src/dsp.h. Поддерживаемый Pytyliki Workbench находится в desktop/pytyliki_desktop.py и вызывает проверенный нативный CLI для чтения профиля процессора и ограниченных измерений. Настройка оборудования через него не выполняется.

## Поток данных

~~~text
процессор хоста
     |
     v
профиль только для чтения
     |
     +----> ограниченные наборы измерений
                    |
                    v
          статистика и контрольные суммы
                    |
                    v
             pytyliki.report.v1
~~~

Измерение описывает одну машину, сборку, нагрузку и запуск. При сравнении результатов сохраняйте параметры повторов. Отчёт ISA-возможностей не доказывает, что каждая указанная инструкция была выполнена.

## Требования

- CMake версии 3.16 или новее.
- Компилятор C11: GCC, Clang или MSVC.
- Git.
- Python 3.10+ и Tkinter для настольного Workbench. Tkinter входит в стандартные дистрибутивы Python для Windows.
- Сейчас самостоятельный настольный пакет публикуется для Windows.

## Сборка поддерживаемого нативного Workbench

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

Отдельная историческая программа с множеством команд (src/cli.c) сохранена для согласования API и не входит в путь выпуска desktop-версии. Не используйте её как backend Workbench.

## Команды Workbench

- --profile --json: отчёт только для чтения об идентификаторе CPU, памяти и ISA-возможностях.
- --suite --repeat 1..10 --json: один разогревочный проход, затем ограниченные тесты CPU, памяти и матричных вычислений с контрольными суммами каждого запуска.
- Формат JSON использует оболочку pytyliki.report.v1.


## Параметры сборки

| Параметр | Значение по умолчанию | Назначение |
|---|---:|---|
| BUILD_TESTING | По умолчанию проекта | Настройка тестовых целей |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Включает ASan и UBSan для GCC или Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Включает необязательный read-only адаптер Linux EDAC |
| PYTYLIKI_BUILD_LEGACY_WIN32_GUI | OFF | Включает устаревший исходник Win32 GUI; он не входит в поддерживаемый Workbench |
| REAPER_SOURCE_DIR | Пусто | Явный локальный checkout Reaper для необязательного моста PytyRe |

Необязательные интеграции с соседними репозиториями автоматически не загружаются. При их включении задайте доверенный локальный путь к исходникам.

## Архитектура и документация

- [Архитектура](docs/ARCHITECTURE.md)
- [Матрица возможностей и границы реализации](docs/FEATURES.md)
- [Первая сборка и интерпретация результатов](docs/ONBOARDING.md)
- [Безопасность и границы доверия](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Индекс документации](docs/README.md)
- [Участие в проекте](CONTRIBUTING.md)

Pytyliki распространяется по лицензии [Apache-2.0](LICENSE).

## Общая визуальная система

Репозиторий использует [цветовую систему IVHS Triad 22](design-system/IVHS_COLOR_SYSTEM_V1.md). Проверить канонический набор из 22 цветовых токенов можно командой python design-system/validate_palette.py.

## Материалы для новых участников

- [Начало работы](GETTING_STARTED.ru.md) — сборка, запуск и проверка первого поддерживаемого сценария.
- [Частые вопросы](FAQ.ru.md) — ответы на типичные вопросы и описание границ проекта.
