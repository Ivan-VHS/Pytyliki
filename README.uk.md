# Pytyliki

![Pytyliki — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** Проєкт є частиною інженерного портфеля зі спільною візуальною оболонкою; призначення Pytyliki, технічні межі та фактична зрілість залишаються визначальними. [Стандарт бренду портфеля](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_BRAND_STANDARD_V1.md).

**Набір засобів діагностики процесора та відтворюваних вимірювань на C11.**

Pytyliki зчитує характеристики процесора хоста й запускає обмежені CPU-, memory- та числові тести. Результати супроводжуються профілем машини, параметрами запуску й контрольними сумами. Основний підтверджений користувацький інтерфейс — CLI.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## Можливості та межі

| Підсистема | Призначення | Обмеження |
|---|---|---|
| Профіль процесора | Ідентифікатор, логічна топологія, пам’ять та ISA-флаги | Лише читання даних хоста |
| Набори вимірювань | Обмежені CPU-, memory- та числові навантаження | Результат стосується конкретної машини й запуску |
| Формат звіту | Версіонований JSON pytyliki.report.v1 | Свідчення вимірювання, не універсальний рейтинг |
| Пам’ять | Перевірені views, slices, arenas і pools | Явні межі доступу |
| Діагностика джерел | Інспекція тексту й діагностика | Не компілює, не запускає й не переписує вхідні файли приховано |
| Embedded-приклади | Контракти MCU, регістрів і MMIO | Fake/test backend, без доступу до фізичних пристроїв |

Інвентаризація процесора не змінює регістри, частоту, напругу, affinity, планування, firmware чи пристрої. Приклади MMIO та DMA є тестовими моделями.

Вихідний код Win32 GUI присутній, але GUI не входить до підтвердженого шляху збирання: src/win_gui.c посилається на відсутній інтерфейс src/dsp.h. Реалізований offline DSP-інтерфейс міститься у src/audio_dsp.h. Не вважайте GUI готовим desktop-застосунком.

## Збирання та тести

Потрібні CMake 3.16+, компілятор C11 і Git.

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

## Запуск діагностики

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

Перший повтор у документованому benchmark workflow використовується для прогріву. Зберігайте метадані запуску й контрольні суми разом зі звітом.

## Конфігурація та документація

- PYTYLIKI_ENABLE_SANITIZERS — ASan і UBSan для GCC/Clang.
- PYTYLIKI_ENABLE_RUST_EDAC — read-only Linux EDAC adapter.
- REAPER_SOURCE_DIR — явний локальний checkout Reaper для додаткового PytyRe bridge.

Зовнішні репозиторії автоматично не завантажуються. Для інтеграції вкажіть довірений локальний шлях.

- [Архітектура](docs/ARCHITECTURE.md)
- [Матриця функцій](docs/FEATURES.md)
- [Перший запуск і тлумачення результатів](docs/ONBOARDING.md)
- [Межі безпеки](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Індекс документації](docs/README.md)
- [Участь у розробці](CONTRIBUTING.md)

Ліцензія: [Apache-2.0](LICENSE).

## Документація для початківців

- [Початок роботи](GETTING_STARTED.uk.md)
- [FAQ](FAQ.uk.md)
