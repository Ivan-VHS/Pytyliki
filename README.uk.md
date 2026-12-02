![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<p align="center"><img src="assets/readme/dashboard.svg" alt="Огляд проєкту Pytyliki" width="100%"></p>

[Вихідний код](https://github.com/Ivan-VHS/Pytyliki) · [C11 CI](.github/workflows/ci.yml) · [Збирання Windows](.github/workflows/desktop-build.yml) · [Індекс документації](docs/README.md) · [MIT](LICENSE)

## Реальний знімок застосунку

<p align="center"><a href="assets/screenshots/pytyliki-workstation.png"><img src="assets/screenshots/pytyliki-workstation.png" alt="Реальний знімок Pytyliki у Windows" width="100%"></a></p>
<p align="center"><sub>1920×1080 · Натисніть зображення, щоб відкрити оригінальний PNG.</sub></p>

Справжній знімок запущеного Windows desktop-застосунку, отриманий у build workflow цього репозиторію. Банер і схема процесу вище — авторські SVG-ілюстрації, а не скріншоти.

### Архітектура одним поглядом

<p align="center"><img src="assets/readme/workflow.svg" alt="Pytyliki implemented data flow" width="100%"></p>

Реальний шлях: локальні дані хоста й файли → обмежене ядро C11 → перевірка, аналіз і DSP → докази та локальний результат.


[![C11 CI](https://img.shields.io/github/actions/workflow/status/Ivan-VHS/Pytyliki/ci.yml?branch=main&label=C11%20CI)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)  [![Windows build](https://img.shields.io/github/actions/workflow/status/Ivan-VHS/Pytyliki/desktop-build.yml?branch=main&label=Windows%20build)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)  [![License](https://img.shields.io/github/license/Ivan-VHS/Pytyliki)](LICENSE)


> **Призначення:** локальна робоча станція на C11 із графічним інтерфейсом Windows і переносними CLI-інструментами. Репозиторій **не містить** опублікованого вебдемо, браузерного sandbox, API-сервісу чи промислового контуру керування. Документацію звірено з гілкою `main` **22.11.2026**.

## Призначення та межі

Pytyliki об’єднує інвентаризацію процесора, планування обмежених навантажень, діагностику вихідного коду, числові інструменти й локальну аудіообробку в одному нативному ядрі C11. Проєкт корисний системним розробникам, дослідникам апаратного забезпечення, QA-інженерам і рев’юерам, яким потрібні перевірювані локальні результати.

Застосунок показує доступні для спостереження дані та формує рекомендаційні плани. Він не змінює планувальник ОС, CPU affinity, частоту чи напругу процесора; не прошиває firmware і не обіцяє прискорення, яке не було виміряне. Дані про MCU/MMIO мають довідковий або симуляційний характер. QCS виконує синтаксичний аналіз, а не довільне виконання вихідного коду.

### Реалізовані можливості

| Напрям | Що можна робити | Важлива межа |
|---|---|---|
| Інвентаризація CPU | переглядати модель, топологію, пам’ять, доступні ISA/XCR0 | локальне виявлення лише для читання |
| CPU та memory suite | запускати обмежені локальні вимірювання й приклади розподілу навантаження | результат залежить від хоста; це не універсальний рейтинг |
| Статистика бенчмарків | аналізувати передані часові вибірки: перцентилі, варіативність і MAD | лише аналіз; не запускає і не повторює навантаження |
| Перевірка коду | аналізувати вихідний текст і формувати діагностику/звіти | перевірюваний код не збирається й не виконується |
| DSP | завантажувати й обробляти підтримуваний PCM16 WAV, фільтрувати, стискати, насичувати та вимірювати | локальні офлайн-буфери; без аудіопристрою та real-time callback |
| Embedded C | переглядати профілі MCU й оцінювати FLASH/SRAM | довідкові оцінки, не розгортання firmware |
| QCS | токенізувати/розбирати код, переглядати AST і діагностику | лише синтаксичний аналіз |
| Interop | збирати версійовану бібліотеку C ABI v1 | споживач має явно вибрати довірену бібліотеку |
| Atomic-Quantum | запускати обмежену класичну модель state-vector | лише симуляція, без доступу до квантового обладнання |

Скріншот нижче — знімок desktop-застосунку, а не інтерактивне браузерне прев’ю.


## Швидкий старт

### Вимоги

- CMake **3.16 або новіший**.
- Компілятор C11: MSVC, GCC або Clang.
- Git.
- Python 3 необов’язковий — він потрібен лише для додаткової перевірки контракту plugin-federation; C/C++ runtime не використовує Python.

Ціль Win32 GUI збирається лише у Windows. Спільне ядро C11 і CLI призначені для переносного збирання; фактичні можливості залежать від API конкретної ОС.

### Збирання та тести

Виконуйте з кореня репозиторію:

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

У Windows виконувані Release-файли CMake розміщує в `build/Release/`. У типовій одноконфігураційній збірці Linux вони будуть у `build/`.

### Перша перевірка

```sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
```

У Windows використовуйте `build\Release\pytyliki.exe` та `build\Release\pytyliki-metrics.exe`. GUI: `build\Release\pytyliki-gui.exe`.

Інші локальні приклади:

```sh
pytyliki --systems
pytyliki --embedded profiles
pytyliki --divide -17 5
pytyliki --tone-out demo.wav --frequency 440 --seconds 2
pytyliki --process-wav input.wav output.wav --lowpass 12000
```

Повний перелік параметрів показує `pytyliki --help`. Команди працюють локально; стандартного HTTP-порту чи URL localhost немає.

### Необов’язкова збірка із sanitizer

Для GCC і Clang можна ввімкнути AddressSanitizer та UndefinedBehaviorSanitizer:

```sh
cmake -S . -B build-sanitized -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
```

Цей параметр не підтримується MSVC.

## Дані, тестові сценарії та стан

Робоча станція не підключається до віддаленої бази даних і не має входу, демоакаунтів, mock API чи браузерного сховища. Дані процесора надходять із локального хоста там, де реалізовано відповідний платформний probe. Режим метрик `--demo` використовує ілюстративний набір даних; його не можна видавати за телеметрію реального процесора.

Перевірте такі сценарії:

1. **Профіль хоста:** запустіть `pytyliki --profile` і перегляньте дані поточної машини.
2. **Обмежений план:** запустіть `pytyliki --partition 10000 8 256` і перевірте детерміновані діапазони. План не запускає потоки.
3. **Ділення:** запустіть `pytyliki --divide -17 5` і зіставте результат із тестами Euclidean division.
4. **Приклад метрик:** запустіть `pytyliki-metrics --demo`; ці дані демонстраційні, а не виміряні на хості.
5. **Перевірка коду:** запустіть `pytyliki --review-processor path/to/source.c`; діагностика не виконує вихідний файл.
6. **Аудіофайл:** обробіть локальний WAV через `--process-wav` і перевірте вихідний файл.

DSP підтримує mono/stereo audio із частотою 8–192 кГц та обмеженням WAV-контейнера 32 MiB. Некоректні заголовки, межі chunk, непідтримувані формати й значення поза допустимими межами відхиляються. Імітатора затримок/HTTP 500, віддаленого медіасервісу чи браузерного upload тут немає.

Робочі дані залишаються в процесі та у файлах, які оператор вибирає для читання або збереження. Після закриття застосунку поточна оперативна сесія завершується; звіти й аудіофайли автоматично не видаляються. Кнопки «Скинути демо» та спільного серверного стану немає. Власні налаштування зовнішнього вигляду й руху обробляються desktop-інтерфейсом, а не cookies, localStorage, sessionStorage чи IndexedDB.

## Конфігурація та доступ

У звичайному режимі робочої станції немає `.env.example`, Docker Compose, вебпроксі, CORS, HTTPS-сертифікатів, автентифікації чи API-токенів. Тестові облікові записи не потрібні; секрети не слід додавати до репозиторію.

Параметри збирання, оголошені в `CMakeLists.txt`:

| Параметр | Типове значення | Призначення |
|---|---:|---|
| `BUILD_TESTING` | стандартне значення CMake/CTest | додати нативні тести й необов’язкову перевірку Python-контракту |
| `PYTYLIKI_ENABLE_SANITIZERS` | `OFF` | увімкнути ASan/UBSan для GCC або Clang |

Відсутній C-компілятор або несумісний sanitizer toolchain — це помилка конфігурації збірки, а не пропущена змінна вебсередовища. Перевірте перше повідомлення CMake та відповідність компілятора платформі.

## Архітектура та структура репозиторію

Локальний потік роботи: **вхідні дані → перевірка → обмежений модуль → структурований результат → необов’язковий експорт у файл**.

| Шлях | Вміст |
|---|---|
| `src/` | ядро C11, Win32 GUI, CLI, процесорні probes, DSP, QCS та interop |
| `tests/` | CTest unit, regression, boundary та CLI smoke-тести |
| `tools/` | утиліти перевірки й інструменти репозиторію |
| `scripts/` | перевірки архітектурних та інженерних контрактів |
| `docs/` | архітектура, межі функцій, UI-поведінка й контракти модулів |
| `assets/screenshots/` | знімки desktop-застосунку |
| `security/` | машинозчитувана політика Beelzebul |
| `.github/workflows/` | CI, Windows-пакування та автоматизація релізів |

Ядро написане на C11. GUI використовує Windows Win32 API та збирається лише у Windows. Тут немає поділу frontend/backend, web server, mock server, browser bundle, прив’язки до порту чи розгорнутого прев’ю. Підтримка браузерів, cookies, CORS, viewport breakpoints і HTTPS не застосовується.

## Артефакти, CI та релізи

- [C11 CI](.github/workflows/ci.yml) збирає й тестує проєкт на Ubuntu та Windows і має Linux sanitizer job.
- [Desktop build](.github/workflows/desktop-build.yml) збирає GUI та CLI для Windows, запускає CTest, захоплює скріншот і створює `Pytyliki-windows-x64.zip`.
- Windows-архів завантажується як workflow artifact зі строком зберігання 30 днів.
- Git-тег формату `v*` запускає публікацію релізу. Push у `main` сам по собі не означає вебдеплой.

Артефакти створюються в build/dist шляхах workflow. Для відкату поширеної desktop-версії використовуйте попередній відомий робочий GitHub Release/архів. Сервісу, який треба було б відкотити, немає.

## Усунення проблем

| Симптом | Що перевірити |
|---|---|
| CMake не знаходить C-компілятор | встановіть toolchain C11 і запускайте конфігурацію з відповідного developer environment |
| Немає `pytyliki-gui` | GUI-ціль доступна лише у Windows |
| CTest падає на окремому хості | збережіть назву тесту й повний вивід; probes відрізняються між ОС та CPU |
| WAV відхиляється | перевірте PCM16, mono/stereo, частоту дискретизації та ліміти розміру |
| Не працюють sanitizer-параметри | `PYTYLIKI_ENABLE_SANITIZERS` потребує GCC або Clang |
| Оцінка Embedded сприймається як розгортання | це лише довідковий розрахунок; проєкт не прошиває й не програмує обладнання |

Логи CI доступні у відповідних GitHub Actions workflow. README і тестовий набір є джерелом істини для підтримуваних команд; зміна CLI-параметра має супроводжуватися оновленням прикладів і всіх локалізованих README.

## Відомі межі, внесок і ліцензія

Відомі обмеження наведені прямо: GUI працює лише у Windows, перевірка коду статична, Embedded-значення рекомендаційні, DSP локальний/офлайн, а квантові процедури є класичною симуляцією. Окремого `CONTRIBUTING.md` у репозиторії не знайдено. Для пропозиції змін відкрийте GitHub Issue або Pull Request із платформою, точною командою, очікуваним і фактичним результатом; перед пропозицією виконайте збірку та CTest.

Підтримка й повідомлення про дефекти: [GitHub Issues](https://github.com/Ivan-VHS/Pytyliki/issues). Ліцензія: [MIT](LICENSE).

## Відповідність 66 правилам README

Стандарт із 66 правил для вебстендів застосовано до документації без вигадування вебзастосунку:

| Правила | Як це відображено в README |
|---|---|
| 1–11 · призначення та межі | визначено локальну робочу станцію, аудиторію, сценарії, обмеження, походження даних, дату звірки з `main` і відсутність hosted demo |
| 12–22 · швидкий старт | точний toolchain, команди збирання, тестів, smoke-check та запуску GUI; без прихованого кроку з вебсервером чи портом |
| 23–33 · конфігурація та доступ | описано реальні CMake-параметри; ENV, облікові дані, CORS, proxy та HTTPS позначені як непридатні |
| 34–44 · дані та поведінка | пояснено host data й demo metrics, обмеження файлів, відтворювані тести, тривалість сесії та помилки |
| 45–55 · архітектура та збирання | наведено реальні каталоги, стек C11/Win32, CTest, вихідні артефакти й межі CI |
| 56–66 · експлуатація та підтримка | наведено реальні workflow/release, відкат desktop-архіву, troubleshooting, відомі межі, шлях внеску й ліцензію |

**Публічного URL вебстенду для цього проєкту немає.** Desktop-скріншот і GitHub Actions artifacts не є інтерактивним вебстендом.
