<!-- Pytyliki README · Русский · top-tier repository identity v1 -->
<div align="center">
<img src="config/assets/readme/hero-banner-dark.svg" alt="Pytyliki systems workbench hero artwork" width="100%" />
<img src="config/assets/readme/dashboard.svg" alt="Pytyliki dashboard visual" width="49%" />
<img src="config/assets/readme/workflow.svg" alt="Pytyliki workflow visual" width="49%" />

# Pytyliki — системная среда для процессоров на C11

**Нативная среда для обнаружения оборудования, измерения ограниченных нагрузок и исследования систем низкого уровня.**

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<img src="https://img.shields.io/badge/Core-C11-171717?style=for-the-badge" alt="C11 native core" />
<img src="https://img.shields.io/badge/Build-CMake%203.16%2B-d4af37?style=for-the-badge" alt="CMake 3.16 or newer" />
<img src="https://img.shields.io/badge/Targets-Windows%20%7C%20Linux-171717?style=for-the-badge" alt="Windows and Linux targets" />
</div>

## Обзор

Pytyliki — системная среда на C11 для чтения сведений о процессоре и памяти, контролируемых аппаратных измерений, статической диагностики исходного кода и ограниченных экспериментов с памятью. Она делает поведение низкоуровневых компонентов доступным для анализа, не превращая проверку в администрирование узла.

## Основные возможности

- Чтение сведений о CPU, памяти и доступных наборах инструкций без изменения состояния системы.
- Ограниченные нагрузки CPU, памяти и матриц для локальных измерений, зависящих от оборудования.
- Статическая диагностика исходников без запуска или перезаписи проверяемых файлов.
- Ограниченные арены, контрольные точки и пулы блоков для экспериментов с памятью.
- Версионированный C ABI для явно настроенных нативных интеграций.

## Рабочий процесс

Обнаружить оборудование → изучить возможности → запустить ограниченную нагрузку → проверить диагностику и измерения → сохранить воспроизводимую запись.

## Быстрый старт

CMake 3.16+ и компилятор с поддержкой C11. Поддерживаются процессы сборки из исходников для Windows и Linux; настольная среда ориентирована на Windows.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Требования

**Нативное ядро:** C11 · **Сборка:** CMake 3.16+ · **Цели:** Windows и Linux (настольная среда ориентирована на Windows)

## Инженерные границы

Результаты тестов зависят от оборудования, компилятора, параметров сборки и нагрузки; это не универсальный рейтинг. Анализ исходников не запускает проверяемую программу. Необязательные интеграции Rust EDAC и Reaper включаются отдельно при конфигурации.

## Распределение ответственности

Среда на C11 отвечает за низкоуровневую работу с оборудованием. Reaper управляет процессами, политиками, контрактами подтверждения и автоматизацией.

## Документация

Документация и материалы проекта

- [Getting started](docs/GETTING_STARTED.md)
- [Architecture](docs/ARCHITECTURE_2.md)
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Security](docs/SECURITY.md)
- [Contributing](docs/CONTRIBUTING.md)
- [License](LICENSE)

## Сборка и тесты

Настройте конфигурацию, соберите проект и запустите набор нативных тестов:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Участие и лицензия

Contributions should follow [CONTRIBUTING.md](docs/CONTRIBUTING.md). Security reports belong under the process documented in [SECURITY.md](docs/SECURITY.md). The repository is distributed under the terms in [LICENSE](LICENSE).

---

<sub>Maintained by [Ivan-VHS](https://github.com/Ivan-VHS). Project visuals describe the workbench and its documented workflows; measurements remain hardware-dependent.</sub>
