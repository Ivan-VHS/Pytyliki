![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

# Pytyliki

**Знай свою машину. Вимірюй. Зберігай докази.**

Pytyliki — локальна робоча станція для дослідження процесорних систем із нативним ядром C11. Вона визначає топологію CPU та доступні набори інструкцій, запускає обмежені CPU- і memory-навантаження, надає примітиви пам’яті й числових операцій, а також перевіряє структуру вихідного коду без виконання досліджуваної програми.

**Для кого:** системні розробники, інженери продуктивності й технічні лабораторії, яким потрібні повторювані вимірювання конкретної машини, а не універсальні benchmark-рейтинги.

**Основний цикл:** `Спостерігати → Вимірювати → Пояснювати`

[Швидкий старт](docs/ONBOARDING.md) · [Матриця можливостей](docs/FEATURES.md) · [Архітектура](docs/ARCHITECTURE.md) · [Межі довіри](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Документація](docs/README.md)

[English](README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md)

---

## Що можна робити

- **Визначати процесор.** Переглядати модель CPU, виробника, логічну топологію, обсяг пам’яті та заявлені ISA-можливості.
- **Перевіряти доступний векторний стан.** Під час оцінювання AVX враховується стан XCR0 під керуванням ОС; виявлення можливостей не виконує SIMD-інструкції.
- **Запускати обмежені навантаження.** Виконувати CPU-, memory- і matrix-набори з повторами, окремим прогріванням, контрольними сумами та прапорцями цілісності.
- **Безпечно досліджувати вихідний код.** Запускати статичну діагностику й перевірки синтаксису QCS без виконання або переписування досліджуваної програми.
- **Використовувати нативні примітиви.** Працювати з типізованими представленнями пам’яті, обмеженими аренами, пулами та числовими операціями.
- **Передавати свідчення.** Формувати версіоновані JSON-звіти й інтегруватися через явний C ABI з буферами, що належать стороні-виклику.

## Стан реалізації

| Напрям | Статус | Межа |
|---|---|---|
| Виявлення CPU на C11, обмежені CPU/memory benchmarks, примітиви пам’яті та чисел, статична діагностика, версіонований C ABI | `DONE` | Локальна діагностика та нативна інтеграція через caller-owned buffers |
| Embedded-workbench і 20 низькорівневих апаратних framework-контрактів | `PARTIAL` | Reference-контракти C11 і fake/test backend |
| Офлайн-аналіз аудіо | `PARTIAL` | Аналіз mono/stereo float-буферів у пам’яті лише для читання |
| Фізичний MMIO/DMA, привілейоване керування ціллю, firmware programming і source compiler Pytyliki | Не постачаються | Не випливають із наявності reference-контрактів |

Контракт або каталог не доводить готовність реалізації. Hardware framework не є фізичним стеком драйверів. Офлайн-аналіз аудіо — не WAV-процесор, стійка ефектів, синтезатор або realtime-рушій. Див. [можливості](docs/FEATURES.md) та [інженерні перевірки](docs/ENGINEERING.md).

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## Швидкий старт

Потрібні CMake 3.16+, компілятор C11 (MSVC, GCC або Clang) і Git.

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
```

### Windows (MSVC)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
```

Для нативної робочої станції Windows скористайтеся [посібником для початку роботи](docs/ONBOARDING.md). GUI доступний лише у Windows; C11 core та CLI збираються й тестуються в CI проєкту на Linux і Windows. Сертифікація ARM64 тут не заявляється.

## Модель довіри

- **Виявлення лише для читання.** Профілювання не змінює CPU-регістри, affinity, планування, напругу, частоту або налаштування пристроїв.
- **Без дій із драйверами й прошивкою.** Pytyliki не встановлює, не оновлює та не переналаштовує драйвери й не прошиває firmware.
- **Локально за замовчуванням.** Основна діагностика не надсилає автоматичну телеметрію.
- **Обмеження за замовчуванням.** Навантаження й операції з пам’яттю мають визначені межі входів, ітерацій або місткості.
- **Свідчення замість рейтингів.** Результат описує конкретну машину за конкретних умов. Температура, політика живлення та фонові процеси впливають на вимірювання.

## Поширені запитання

**Pytyliki оптимізує або переналаштовує ПК?** Ні. Виявлення обладнання працює лише на читання; benchmarks вимірюють обмежені навантаження.

# Каталог 33 функцій лабораторії блокчейну та процесорних систем
./build/pytyliki --systems-lab

# Створити тестовий PCM16 WAV, 48 кГц
./build/pytyliki --tone-out test-tone.wav --frequency 440 --seconds 3

**Pytyliki — це мова програмування або заміна Reaper?** Ні. Це нативна системна робоча станція на C11 і поверхня інтеграції, а не друга мова загального призначення.

## Документація та участь

Почніть із [onboarding](docs/ONBOARDING.md), потім перегляньте [статистику benchmark](docs/BENCHMARK_STATISTICS.md), [Embedded C workbench](docs/EMBEDDED_C.md), [QCS inspection](docs/QCS_NATIVE.md) та [інтеграцію Reaper](docs/REAPER_INTEGRATION.md).

Перед внеском прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Про вразливості повідомляйте через [SECURITY.md](SECURITY.md). Pytyliki поширюється за [MIT License](LICENSE).

- **Лабораторія блокчейну та процесорних систем:** 33 C API для Merkle-доказів, виділення EVM-селекторів, аналізу trace, ізольованої симуляції fork, SPSC-черг, модульної арифметики та планування CPU-оптимізацій. ZK, міжмережевий relay, криптографічна перевірка й FPGA-синтез потребують явних адаптерів; фізичні налаштування CPU та прошивки не змінюються. Див. [контракт лабораторії](docs/BLOCKCHAIN_CPU_SYSTEMS_LAB.md).

## CI, якість і безпека

GitHub Actions збирає та тестує проєкт на **Ubuntu і Windows**. Окреме завдання Linux запускає тести з AddressSanitizer і UndefinedBehaviorSanitizer. Актуальний статус коміту визначають результати CMake/CTest.

Pytyliki дотримується чітких меж локальних операцій:

- Збір даних про процесор доступний лише для читання. Записів у firmware, BIOS/UEFI, microcode, частоти, напругу, ліміти потужності, ядро ОС, драйвери чи регістри пристроїв немає.
- Аналізатор коду не запускає й не переписує файли, які перевіряє.
- Бенчмарки обмежені за обсягом і залежать від обладнання, ОС, компілятора та навантаження; прискорення не обіцяється.
- Рекомендаційні оцінки та плани не є сертифікацією обладнання або доказом автономної оптимізації.
- Локальна обробка аудіо працює з обмеженими PCM16 WAV-буферами.

## Сумісність

| Параметр | Поточний статус |
|---|---|
| Реалізація | ISO C11 |
| Перевірені CI-платформи | Windows і Linux |
| Настільний інтерфейс | Нативний Win32 GUI у Windows |
| Формати даних | JSON-звіти; PCM16 WAV |
| Збирання й тестування | CMake + CTest |
| Не заявляється | Підтримка macOS, гарантована продуктивність ARM64/x86_64, промисловий RTL/FPGA-синтез або автономний трансформер коду |

## Документація

- [Архітектура](docs/ARCHITECTURE.md)
- [Маршрутизація APSIA 2.0](docs/APSIA_2.0.md)
- [Механізм апаратних правил](docs/HARDWARE_RULE_ENGINE.md)
- [Таксономія процесорів](docs/PROCESSOR_TAXONOMY.md)
- [Політика перевірки платформ](docs/PLATFORM_VALIDATION_POLICY.md)
- [Модель рекурсивної еволюції](docs/RECURSIVE_EVOLUTION.md)
- [Аудит якості](docs/QUALITY_AUDIT_0.7.1.md)


## Нативний desktop-застосунок

У проєкті вже є нативний **Win32 GUI**. Пакет Windows x64 містить:
- `pytyliki-gui.exe` — настільний інтерфейс для інвентаризації CPU, аналізу коду та інструментів PCM16/DSP.
- `pytyliki.exe` — консольна робоча станція.
- `pytyliki-apsia.exe` — інструмент маршрутизації APSIA.

- [Релізи Windows x64](https://github.com/Ivan-VHS/Pytyliki/releases)
- [Збирання застосунку та CI-артефакти](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
- [Останні запуски збирання](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml?query=branch%3Amain)

Успішна збірка публікує `Pytyliki-windows-x64.zip`; тег `v*` створює GitHub Release. GUI доступний лише у Windows; Linux CI перевіряє переносне ядро C11 та CLI.


[Доктрина й управління](docs/HUMAN_FIRST_GOVERNANCE.md) · [Дизайн-система Anatidae](docs/ANATIDAE_DESKTOP_DESIGN_SYSTEM.md) · [Архітектура UI/UX](docs/UI_UX_ARCHITECTURE.md) · [12 принципів анімації](docs/DISNEY_MOTION_SYSTEM.md) · [Клінічна безпека](docs/clinical-safety-architecture.md) · [Контракт проєкту](docs/UNIFIED_PROJECT_CONTRACT.md)
[Релізи Windows](https://github.com/Ivan-VHS/Pytyliki/releases) · [Збирання desktop](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## Інженерна доктрина Anatidae

- **Людина й згода передусім:** виявлення, аналіз та експорт розділені; експорт і передавання звітів, а також телеметрія захищені окремими рольовими перевірками згоди.
- **Обмежені й безпечні операції:** перевіряються вхідні дані, переповнення, межі зрізів і ліміти навантаження. Виявлення процесора та аналіз джерел працюють лише на читання; запис до BIOS/UEFI, прошивки, мікрокоду, драйверів і регістрів пристроїв не виконується. Симуляція чітко позначається.
- **Доступний інтерфейс:** єдина дизайн-система, зрозуміла ієрархія, керування клавіатурою, видимий фокус, достатній контраст, локалізація та підтримка зменшення руху.
- **Осмислена анімація:** рух допомагає показувати стан і зворотний зв’язок, але не замінює зрозумілі статуси й не стає обов’язковою умовою роботи.
- **Перевірювані твердження:** реалізовані модулі відокремлюються від довідкових профілів, симуляцій і рекомендаційних оцінок. Фактичні можливості визначають код і тести.

Це стандарт проєктування, а не твердження, що кожну запропоновану доктриною функцію вже реалізовано.

## Ліцензія

Проєкт поширюється за ліцензією [MIT](LICENSE).

## Додаткове покращення ядра пам’яті

Пул фіксованих блоків тепер переглядає bitmap побайтно: повністю зайняті байти пропускаються, а перший вільний блок у першому неповному байті зберігає детермінований first-fit. Це зменшує зайві перевірки вже заповнених блоків без зміни порядку виділення. Тест перевіряє заповнення 16 блоків, відмову після вичерпання, повторне використання звільненого блока та коректність лічильника зайнятості.


## Екосистема проєктів

Цей репозиторій входить до федерації трьох самостійних проєктів. Reaper відповідає за мову, середовище виконання й оркестрацію; OPlague — за інвентаризацію пристроїв Windows та аналіз пакетів драйверів без змін; Pytyliki — за ядро процесорних, memory- та математичних операцій на C11. See the [Матриця взаємозв’язків 3 × 3](https://github.com/Ivan-VHS/Reaper/blob/main/docs/PROJECT_FEDERATION_MATRIX.md) for the 3 × 3 cross-product, implemented interfaces, data directions and safety boundaries.

- [Reaper — мова й оркестрація] (https://github.com/Ivan-VHS/Reaper/blob/main/README.uk.md) · [integration contract](https://github.com/Ivan-VHS/Reaper/blob/main/docs/FEDERATED_INTEGRATION.md)
- [OPlague — аналіз пристроїв і драйверів] (https://github.com/Ivan-VHS/OPlague/blob/main/README.uk.md) · [integration contract](https://github.com/Ivan-VHS/OPlague/blob/main/docs/FEDERATED_INTEGRATION.md)
- [Pytyliki — процесорне ядро C11] (https://github.com/Ivan-VHS/Pytyliki/blob/main/README.uk.md) · [integration contract](https://github.com/Ivan-VHS/Pytyliki/blob/main/docs/FEDERATED_INTEGRATION.md)
