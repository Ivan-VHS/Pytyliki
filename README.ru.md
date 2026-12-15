# Pytyliki

![Pytyliki — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** Проект входит в инженерный портфель с общей визуальной оболочкой; назначение Pytyliki, технические границы и фактическая зрелость остаются определяющими. [Стандарт портфельного бренда](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_BRAND_STANDARD_V1.md).

**Набор средств диагностики процессора и повторяемых измерений на C11.**

Pytyliki считывает характеристики процессора хоста и запускает ограниченные CPU-, memory- и численные тесты. Результаты сопровождаются профилем машины, настройками запуска и контрольными суммами. Основной подтверждённый пользовательский интерфейс проекта — CLI.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## Возможности и границы

| Подсистема | Назначение | Ограничение |
|---|---|---|
| Профиль процессора | Идентификатор, логическая топология, память и доступные ISA-флаги | Только чтение данных хоста |
| Наборы измерений | Ограниченные CPU-, memory- и численные нагрузки | Результат относится к конкретной машине и запуску |
| Формат отчёта | Версионированный JSON pytyliki.report.v1 | Свидетельство измерения, не универсальный рейтинг |
| Память | Проверяемые views, slices, arenas и pools | Явные границы доступа |
| Диагностика исходников | Инспекция текста и диагностика | Не компилирует, не запускает и не переписывает входные файлы скрытно |
| Embedded-примеры | Контракты MCU, регистров и MMIO | Fake/test backend, без доступа к физическим устройствам |

Инвентаризация процессора не изменяет регистры, частоту, напряжение, affinity, планирование, firmware или устройства. Примеры MMIO и DMA работают как тестовые модели.

Исходный код Win32 GUI присутствует, но GUI не входит в подтверждённый путь сборки: src/win_gui.c ссылается на отсутствующий интерфейс src/dsp.h. Реализованный offline DSP-интерфейс находится в src/audio_dsp.h. Не считайте GUI выпущенным desktop-приложением.

## Сборка и тесты

Требуются CMake 3.16+, компилятор C11 и Git.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Windows/MSVC:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## Запуск диагностики

Linux:

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
~~~

Windows:

~~~powershell
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --profile --suite --repeat 3 --json
~~~

Первый повтор в документированном benchmark workflow используется как прогрев. Сохраняйте метаданные запуска и контрольные суммы вместе с отчётом.

## Ключевые настройки

| Опция | Назначение |
|---|---|
| PYTYLIKI_ENABLE_SANITIZERS | ASan и UBSan для GCC/Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | Неизменяющий Linux EDAC adapter |
| REAPER_SOURCE_DIR | Явный локальный checkout Reaper для дополнительного PytyRe bridge |

Внешние репозитории автоматически не загружаются. Для интеграции указывается доверенный локальный путь.

## Документация

- [Архитектура](docs/ARCHITECTURE.md)
- [Матрица функций и границы реализации](docs/FEATURES.md)
- [Первый запуск и интерпретация результатов](docs/ONBOARDING.md)
- [Границы безопасности](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Индекс документации](docs/README.md)
- [Участие в разработке](CONTRIBUTING.md)

Лицензия: [Apache-2.0](LICENSE).

## Документация для новичков

- [Начало работы](GETTING_STARTED.ru.md)
- [FAQ](FAQ.ru.md)
