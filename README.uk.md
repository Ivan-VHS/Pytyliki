![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<p align="center"><img src="assets/readme/dashboard.svg" alt="Огляд проєкту Pytyliki" width="100%"></p>

> Локальна робоча станція на C11 для виявлення характеристик процесора, обмежених вимірювань, статичної діагностики вихідного коду та версіонованої native-взаємодії.

**Відомості про проєкт:** розробка · версія CMake-проєкту 0.8.0 · ядро C11 · графічний інтерфейс Windows · ядро та CLI для Windows/Linux · MIT · **Документацію перевірено:** 2026-11-27 UTC

<p align="center"><img src="assets/readme/dashboard.svg" alt="Огляд Pytyliki" width="100%"></p>
<p align="center"><a href="assets/screenshots/pytyliki-workstation.png"><img src="assets/screenshots/pytyliki-workstation.png" alt="Робоча станція Pytyliki у Windows" width="100%"></a></p>

## Призначення та межі

**Межі:** інвентаризація процесора й файлів, локальний аналіз із визначеними лімітами та діагностичні звіти. Збір апаратних даних працює лише на читання. Окрема оборотна affinity-оренда може звузити маску лише поточного worker Pytyliki до процесора, вже дозволеного ОС; глобальне планування, online/offline CPU, частота, напруга й прошивка не змінюються.

Виявлення обладнання не змінює планування CPU, affinity, напругу, частоту, прошивку, драйвери або налаштування пристроїв. Результати бенчмарків описують конкретний локальний запуск, а не універсальний рейтинг продуктивності.

- Топологія CPU, ISA та пам’ять; обмежені вимірювання CPU/пам’яті й приклади розподілу навантаження.
- Аналіз періодичності збоїв потоків і обмежені плани відновлення для потоків під керуванням застосунку.
- Лише читання WHEA/ETW і Linux EDAC, журнал доказів RAS зі знімками та оборотне розміщення поточного потоку.
- Імпорт та аналіз профілів, folded stacks і SVG flamegraphs.
- Діагностика коду, синтаксичний аналіз QCS і довідкові оцінки FLASH/SRAM для MCU.
- Версійований C ABI та структуровані звіти з походженням даних і межами точності.

Деталі: [Можливості](docs/FEATURES.md) · [Архітектура](docs/ARCHITECTURE.md) · [Статистика бенчмарків](docs/BENCHMARK_STATISTICS.md) · [Embedded C](docs/EMBEDDED_C.md) · [QCS](docs/QCS_NATIVE.md) · [Відновлення потоків процесора](docs/PROCESSOR_THREAD_RECOVERY.md) · [Платформні адаптери PTFR](docs/PTFR_PLATFORM_ADAPTERS.md).

- **Робототехніка Reaper:** тринадцять детермінованих груп операцій для датчиків, геометрії, кінематики, траєкторій, обмежень приводів, PID, синхронізації осей, контролю безпеки, кадрів протоколу й симуляції. Регістровий банк залишається внутрішнім симулятором і не звертається до фізичного MMIO.

Потрібні CMake 3.16+, компілятор C11 (MSVC, GCC або Clang) і Git. WHEA-адаптер доступний у Windows; Linux EDAC збирається опційно з Rust stable/Cargo. Swift і Node.js 22 потрібні лише для окремих споживачів доказів.

## Нейромережева підсистема

Ядро C11 містить шість обмежених нейромережевих напрямів: Sokk (топологія та прямий прохід), Above AL (версіоновані контракти), Jumpju (навчання SGD з явним дозволом), Diogo (пакетний висновок), Ghostery (перевірка локальної політики приватності) та SELITOL (перевірка контрактів вузлів). Версія 1 використовує буфери сторони-виклику та щільні CPU-моделі; GPU, генеративні/трансформерні моделі й мережеве федеративне навчання не заявляються. Див. [контракт](contracts/neuro-suite.v1.json) і [технічний опис](docs/NEURO_SUITE.md).

## Збирання та перевірка

Потрібні CMake 3.16+, компілятор C11 (MSVC, GCC або Clang) і Git. Win32 GUI збирається у Windows. Python необов’язковий і використовується для додаткових перевірок контрактів репозиторію; він не є середовищем виконання C11-ядра.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

Корисні перші запуски в Linux:

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
~~~


Перегляд журналу подій Windows і обмежений аналіз історії збоїв:

```sh
./build/pytyliki --thread-recovery tests/fixtures/processor_thread_recovery.csv
./build/pytyliki --thread-recovery-demo
# Лише Windows: читання метаданих WHEA (тільки читання)
./build/pytyliki --ras-whea
```

PTFR формує рекомендації для потоків, якими керує сам застосунок. Записи WHEA залишаються системними свідченнями: серйозність помилки та її зв’язок із worker не виводяться автоматично.

## Специфікації та інтеграція

Для GCC/Clang можна ввімкнути AddressSanitizer та UndefinedBehaviorSanitizer параметром `-DPYTYLIKI_ENABLE_SANITIZERS=ON`.

## Інтерфейси та екосистема

| Інтерфейс | Роль | Межа |
|---|---|---|
| `pytyliki.c-abi.v1` | Native API метрик | Явний шлях до бібліотеки; буфери належать стороні-виклику |
| `octa.pyramid.peer-mesh.v1` | Контракт взаємодії | Версіоновані метадані та явні запити |
| Reaper | Необов’язковий споживач метрик | Native FFI вмикається явно й потребує довіреної ABI-сумісної бібліотеки |
| OPlague | Необов’язковий споживач метрик | Явний вибір довіреної бібліотеки; приховане завантаження заборонене |

Інтеграції не надають апаратних привілеїв і не розширюють read-only-межі виявлення обладнання.

## Документація

- [Огляд можливостей](docs/FEATURES.md) · [Архітектура](docs/ARCHITECTURE.md)
- [Статистика бенчмарків](docs/BENCHMARK_STATISTICS.md) · [Довідкова Embedded C-система](docs/EMBEDDED_C.md)
- [Нативна перевірка QCS](docs/QCS_NATIVE.md) · [Індекс документації](docs/README.md) · [Робототехніка Reaper](docs/REAPER_ROBOTICS.md)
- [Процес релізу](docs/RELEASE.md) · [Формат звітів](docs/REPORT_ENVELOPE.md)
- [Інтеграція з Reaper](docs/REAPER_INTEGRATION.md) · [Спільні стандарти екосистеми](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md)

## Безпека та внесок

Вважайте імпортовані профілі й вихідні файли недовіреними даними. Зберігайте обмеженість і детермінованість аналізу. Не додавайте приховану мережеву активність, привілейовані зміни обладнання, автоматичне встановлення інструментів або запис у прошивку/пристрої.

Перед пропозицією змін прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Про вразливості повідомляйте відповідно до [SECURITY.md](SECURITY.md). Репозиторій поширюється за ліцензією [MIT](LICENSE).

---
<p align="center"><sub>Pytyliki · перевірка README 2026-11-27 UTC</sub></p>
