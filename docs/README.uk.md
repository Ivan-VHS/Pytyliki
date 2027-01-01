<!-- Pytyliki README · Українська · maintained by Ivan-VHS -->
<div align="center">
<img src="assets/readme/hero-banner-dark.svg" alt="Головна графіка системного середовища Pytyliki" width="100%" />
<img src="assets/readme/dashboard.svg" alt="Візуалізація панелі Pytyliki" width="49%" />
<img src="assets/readme/workflow.svg" alt="Схема робочого процесу Pytyliki" width="49%" />

# Pytyliki — системне середовище на C11 для аналізу процесорів

**Досліджуйте обладнання, вимірюйте обмежені навантаження та аналізуйте низькорівневі системи.**

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<img src="https://img.shields.io/badge/C11-native_core-171717?style=for-the-badge" alt="C11 native core" />
<img src="https://img.shields.io/badge/CMake-3.16%2B-f0c94a?style=for-the-badge" alt="CMake 3.16+" />
<img src="https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux-171717?style=for-the-badge" alt="Windows and Linux" />
<img src="https://img.shields.io/badge/README-4_languages-f0c94a?style=for-the-badge" alt="Four languages" />
</div>

Pytyliki — нативне системне середовище для виявлення характеристик процесора, обмежених апаратних тестів, діагностики вихідного коду та інструментів низькорівневої роботи з пам’яттю. Ядро на C11 призначене для аналізу й контрольованих експериментів, а не для адміністрування хоста.

## Можливості

- Читання відомостей про CPU, пам’ять і доступні набори інструкцій без зміни стану системи.
- Обмежені тести CPU, пам’яті та матричних операцій для порівнянь з урахуванням конкретного обладнання.
- Статична діагностика вихідних файлів без їх виконання чи перезапису.
- Обмежені арени, контрольні точки та пули фіксованих блоків для експериментів із пам’яттю.
- Версійований C ABI для явно налаштованих нативних інтеграцій.

## Робочий процес

`Виявлення → аналіз → обмежений тест → перегляд діагностики й вимірювань → збереження відтворюваного результату.`

## Технології

| Area | Details |
|---|---|
| Нативне ядро | C11 |
| Система збирання | CMake 3.16+ |
| Логіка застосунку та інструменти | Reaper (.rpr) |
| Платформи | Windows і Linux; графічне середовище орієнтоване на Windows |
| Додаткові інтеграції | Rust EDAC і Reaper через параметри CMake |

## Збирання та тести

Вимоги: CMake 3.16+ та компілятор із підтримкою C11.

**1. Конфігурація**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
```

**2. Збирання й тести**

```bash
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Межі та безпека

Тести мають обмеження та залежать від обладнання; їхні результати не є універсальним рейтингом. Аналіз вихідного коду не запускає перевірювану програму. Додаткові інтеграції вимкнені, доки їх явно не ввімкнуть під час конфігурації.

## Документація

- [Початок роботи](GETTING_STARTED.md)
- [Архітектура](ARCHITECTURE.md)
- [Єдиний контракт проєкту](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Безпека](SECURITY.md)
- [Участь у розробці](CONTRIBUTING.md)

## Керівник проєкту

[ Ivan-VHS ](https://github.com/Ivan-VHS) · [Ліцензія](LICENSE)

<sub>Матеріали репозиторію: візуалізація робочого середовища та задокументованого процесу.</sub>
