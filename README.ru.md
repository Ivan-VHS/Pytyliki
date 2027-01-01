<!-- Pytyliki README · Русский · maintained by Ivan-VHS -->
<div align="center">
<img src="assets/readme/hero-banner-dark.svg" alt="Главная графика системной среды Pytyliki" width="100%" />
<img src="assets/readme/dashboard.svg" alt="Визуализация панели Pytyliki" width="49%" />
<img src="assets/readme/workflow.svg" alt="Схема рабочего процесса Pytyliki" width="49%" />

# Pytyliki — системная среда на C11 для анализа процессоров

**Исследуйте оборудование, измеряйте ограниченные нагрузки и разбирайтесь в низкоуровневых системах.**

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<img src="https://img.shields.io/badge/C11-native_core-171717?style=for-the-badge" alt="C11 native core" />
<img src="https://img.shields.io/badge/CMake-3.16%2B-f0c94a?style=for-the-badge" alt="CMake 3.16+" />
<img src="https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux-171717?style=for-the-badge" alt="Windows and Linux" />
<img src="https://img.shields.io/badge/README-4_languages-f0c94a?style=for-the-badge" alt="Four languages" />
</div>

Pytyliki — нативная системная среда для обнаружения характеристик процессора, ограниченных аппаратных тестов, диагностики исходного кода и инструментов низкоуровневой работы с памятью. Ядро на C11 рассчитано на анализ и контролируемые эксперименты, а не на администрирование хоста.

## Возможности

- Чтение сведений о CPU, памяти и доступных наборах инструкций без изменения состояния системы.
- Ограниченные тесты CPU, памяти и матричных операций для сравнений с учётом конкретного оборудования.
- Статическая диагностика исходников без их выполнения или перезаписи.
- Ограниченные арены, контрольные точки и пулы фиксированных блоков для экспериментов с памятью.
- Версионированный C ABI для явно настроенных нативных интеграций.

## Рабочий процесс

`Обнаружение → анализ → ограниченный тест → просмотр диагностики и измерений → сохранение воспроизводимого результата.`

## Технологии

| Area | Details |
|---|---|
| Нативное ядро | C11 |
| Система сборки | CMake 3.16+ |
| Логика приложения и инструменты | Reaper (.rpr) |
| Платформы | Windows и Linux; графическая среда ориентирована на Windows |
| Дополнительные интеграции | Rust EDAC и Reaper через параметры CMake |

## Сборка и тесты

Требования: CMake 3.16+ и компилятор с поддержкой C11.

**1. Конфигурация**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
```

**2. Сборка и тесты**

```bash
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Границы и безопасность

Тесты имеют ограничения и зависят от оборудования; их результаты не являются универсальным рейтингом. Анализ исходников не запускает проверяемую программу. Дополнительные интеграции отключены, пока их явно не включат при конфигурации.

## Документация

- [Начало работы](GETTING_STARTED.md)
- [Архитектура](ARCHITECTURE.md)
- [Единый контракт проекта](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Безопасность](SECURITY.md)
- [Участие в разработке](CONTRIBUTING.md)

## Ведущий проекта

[ Ivan-VHS ](https://github.com/Ivan-VHS) · [Лицензия](LICENSE)

<sub>Материалы репозитория: визуализация рабочей среды и документированного процесса.</sub>
