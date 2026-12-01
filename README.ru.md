# Pytyliki

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![README parity](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**Знай свою систему. Измеряй в заданных пределах. Доверяй только доказательствам.**

Pytyliki — локальная рабочая станция для исследования процессорных систем с нативным ядром C11. Она проверяет возможности и топологию процессора, запускает ограниченные нагрузки CPU и памяти, предоставляет примитивы работы с памятью и численные инструменты, а также проверяет структуру исходного кода без выполнения исследуемой программы.

Pytyliki преобразует наблюдения конкретной машины в структурированные результаты. Один запуск не становится универсальным утверждением о производительности.

![Рабочая станция Pytyliki Win32](assets/screenshots/pytyliki-workstation.png)

*Нативная рабочая станция Win32. Графическое приложение доступно только в Windows.*

### Пример вывода CLI

Ниже показан формат, который выдаёт параметр `--profile`; поля в угловых скобках определяются во время запуска и не являются фиксированными эталонными значениями.

~~~text
Architecture: <runtime architecture>
CPU: <runtime CPU model>
Vendor: <runtime vendor>
Logical processors: <detected count>
Family/model: <family>/<model>
Physical memory: <MiB> MiB | available: <MiB> MiB
ISA: SSE2=<0|1> SSE4.2=<0|1> AVX-HW=<0|1> OSXSAVE=<0|1> AVX-OS=<0|1> AVX-usable=<0|1> AVX2-usable=<0|1> AVX512F-usable=<0|1> AES=<0|1> FMA-usable=<0|1> virtualization=<0|1>
AVX-family usable flags include OS-managed XCR0 vector-state validation; capability reporting does not execute SIMD instructions.
~~~

Набор из трёх запусков отдельно показывает прогрев и измеренные запуски:

~~~text
Suite: 3 run(s), 1 warm-up | integer mean <ms> ms | checksum <value> | integrity <PASS|CHECK>
~~~

Для структурированного вывода команда `--profile --suite --repeat 3 --json` формирует версионированный конверт `pytyliki.report.v1`. Секция набора измерений использует `pytyliki.suite.v1` и содержит контрольные суммы каждого запуска, флаги целостности и статистику.

## Контракт безопасности

Pytyliki устанавливает явные границы для аппаратной диагностики и локальных нагрузок:

- **Обнаружение процессора только для чтения.** Профилирование считывает идентификатор процессора, топологию, память и заявленное состояние ISA. Оно не изменяет регистры CPU, планирование, affinity, напряжение или частоту.
- **Никаких операций с драйверами и прошивкой.** Pytyliki не устанавливает, не обновляет и не перенастраивает драйверы, не прошивает устройства и не меняет конфигурацию оборудования.
- **Никакой скрытой сетевой активности.** Основные диагностические сценарии работают локально и не отправляют автоматическую телеметрию. Для дополнительных интеграций нужны явный выбор и настройка.
- **Ограниченные нагрузки.** Диагностические и benchmark-сценарии используют заданные ограничения входных данных, итераций или ёмкости. Измерения не являются гарантией работы в реальном времени.
- **Симуляция — не доступ к оборудованию.** Контракты встроенных регистров и памяти используют fake/test backend. Эти справочные модели не означают наличия физического MMIO/DMA backend или программатора прошивки.
- **Недоверенные входные данные остаются недоверенными.** Импортированные профили и исследуемые исходники считаются внешними данными. Инструменты не устанавливаются и не запускаются скрытно.

## Начало работы

**Требования:** CMake 3.16+, компилятор C11 (MSVC, GCC или Clang) и Git.

### Linux

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --partition 10000 8 256
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-metrics --demo
~~~

### Windows (MSVC)

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --partition 10000 8 256
~~~

В Visual Studio и других многоконфигурационных генераторах исполняемые файлы находятся в `build/Release`. Одноконфигурационные генераторы размещают их непосредственно в `build`.

### Сборка с санитайзерами (GCC / Clang)

~~~sh
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
~~~

**Границы платформ:** CI репозитория собирает и тестирует ядро C11/CLI на хостованных Ubuntu и Windows, а также имеет отдельный Linux job с ASan/UBSan. Win32 GUI собирается только в Windows. В этом README не заявляется сертификация ARM64 или конкретные минимальные версии Windows/Linux; для других CPU/OS целей нужны отдельные доказательства сборки и тестирования.

## Возможности

### Оборудование и измерения

- **Диагностика процессора.** Идентификация CPU, логическая топология, общий и доступный объём памяти.
- **Проверка наборов инструкций.** Флаги SSE, AVX, AVX2, AVX-512, AES и FMA, включая проверку расширенного векторного состояния, управляемого ОС, где она применима.
- **Ограниченные измерения.** Нагрузки CPU, памяти и матриц с фиксированными параметрами, числом повторов, контрольными суммами и проверкой целостности.

### Память, численные инструменты и диагностика

- **Примитивы памяти.** Типизированные представления, срезы с проверкой переполнения, ограниченные арены, контрольные точки rewind и пулы фиксированных блоков.
- **Численные компоненты.** Нативные операции C11 для векторов, расстояний, геометрии и квадратичных форм.
- **Диагностика исходников.** Проверка структуры исходного текста и синтаксиса QCS без выполнения или переписывания исследуемой программы.

### Embedded и нативная интеграция

- **Embedded-справочник.** Просмотр профилей MCU, бюджетов памяти и стартовых шаблонов. Примеры MMIO остаются симуляцией, пока не поставлен отдельный квалифицированный физический backend.
- **Аппаратные контракты.** Исследование ограниченных областей RAM/MMIO, описаний target, барьеров доступа, запросов clock/power и IRQ-диспетчеризации фиксированной ёмкости через fake/test backend.
- **20 нативных аппаратных фреймворков.** Контракты адресных пространств, layout, DMA-дескрипторов, CPU/MMIO, IRQ, atomics, ABI, freestanding, capabilities и проверки системы. Это C11 reference bridge с fake-backend тестами, а не физический стек драйверов и не завершённый компилятор Pytyliki. См. [спецификацию v1](docs/NATIVE_HARDWARE_FRAMEWORKS_V1.md).
- **Нативная интеграция.** Подключение через версионированный C ABI с буферами вызывающей стороны и явным выбором библиотеки. См. контракты интеграции с Reaper и формата отчёта.

## Для контролируемого исследования

Pytyliki разделяет наблюдение, планирование и изменение состояния. Обнаружение процессора доступно только для чтения; benchmark-результаты описывают одну машину под одной нагрузкой и зависят от температуры, режима питания и фоновой активности. Это не универсальные рейтинги.

Низкоуровневый аппаратный контракт — модель границ, а не драйвер устройства. Физические MMIO, DMA, программирование прошивки и привилегированные операции с target требуют отдельных реализаций для конкретного оборудования и явной авторизации.

## Изучите инструментарий

[Обзор возможностей](docs/FEATURES.md) · [Архитектура](docs/ARCHITECTURE.md) · [Статистика benchmark](docs/BENCHMARK_STATISTICS.md) · [Embedded C](docs/EMBEDDED_C.md) · [Проверка QCS](docs/QCS_NATIVE.md) · [Индекс документации](docs/README.md) · [Первые шаги](docs/ONBOARDING.md)

Для нативной интеграции смотрите [интеграцию с Reaper](docs/REAPER_INTEGRATION.md), [формат отчёта](docs/REPORT_ENVELOPE.md), [границы безопасности и доверия](docs/SECURITY_AND_TRUST_BOUNDARIES.md) и [низкоуровневые инженерные правила](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md).

## Простыми словами

Pytyliki наблюдает за компьютером, записывает доступные факты и запускает небольшие контролируемые тесты. Она не ремонтирует, не разгоняет, не перенастраивает и не обновляет машину. Benchmark — это один измеренный запуск, а не обещание для каждого компьютера. Новым читателям стоит начать с [руководства первого запуска](docs/ONBOARDING.md).

## Инженерные принципы и участие в разработке

Локальная работа по умолчанию. Ограниченные ресурсы по замыслу. Явные границы любого аппаратного взаимодействия. Каждый результат должен оставаться объяснимым.

Перед предложением изменений прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Об уязвимостях сообщайте согласно [SECURITY.md](SECURITY.md). Pytyliki распространяется по [лицензии MIT](LICENSE).
