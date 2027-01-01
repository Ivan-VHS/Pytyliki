<!-- Pytyliki README · Русский · top-tier repository identity v1 -->
<!-- Pytyliki / editorial README identity 2027 -->
<div align="center">
<img src="docs/brand/readme-cover-2027.svg" alt="Pytyliki editorial identity cover" width="100%" />
<h1>Pytyliki — системная среда для процессоров на C11</h1>
<p><strong>Нативная среда для обнаружения оборудования, измерения ограниченных нагрузок и исследования систем низкого уровня.</strong></p>
<p><a href="README.md">English</a> · <a href="README.uk.md">Українська</a> · <a href="README.ru.md">Русский</a> · <a href="README.zh-CN.md">简体中文</a></p>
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

## Визуальная айдентика и доказательства

Обложка — редакционный бренд-материал, а не снимок интерфейса. Архитектурные схемы и диаграммы процессов обозначаются именно как схемы. Скриншот программы публикуется только после фиксации конкретной сборки, коммита, платформы и условий захвата; концепт-арт никогда не выдаётся за свидетельство работы приложения.

---

> 见微知著，循证而行。
