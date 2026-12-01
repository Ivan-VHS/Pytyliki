# Pytyliki

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![README parity](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**Знай свою систему. Вимірюй у заданих межах. Довіряй лише доказам.**

Pytyliki — локальна робоча станція для дослідження процесорних систем із нативним ядром C11. Вона перевіряє можливості й топологію процесора, запускає обмежені навантаження CPU та пам’яті, надає примітиви роботи з пам’яттю й числові інструменти, а також перевіряє структуру вихідного коду без виконання досліджуваної програми.

Pytyliki перетворює спостереження конкретної машини на структуровані результати. Один запуск не стає універсальним твердженням про продуктивність.

![Робоча станція Pytyliki Win32](assets/screenshots/pytyliki-workstation.png)

*Нативна робоча станція Win32. Графічний застосунок доступний лише у Windows.*

### Приклад виводу CLI

Нижче наведено формат, який формує параметр `--profile`; поля в кутових дужках визначаються під час запуску й не є фіксованими еталонними значеннями.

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

Триразовий набір вимірювань окремо показує прогрів і виміряні запуски:

~~~text
Suite: 3 run(s), 1 warm-up | integer mean <ms> ms | checksum <value> | integrity <PASS|CHECK>
~~~

Для структурованого виводу команда `--profile --suite --repeat 3 --json` формує версіонований конверт `pytyliki.report.v1`. Секція набору вимірювань використовує `pytyliki.suite.v1` і містить контрольні суми кожного запуску, прапорці цілісності та статистику.

## Контракт безпеки

Pytyliki встановлює явні межі для апаратної діагностики та локальних навантажень:

- **Виявлення процесора лише для читання.** Профілювання зчитує ідентифікацію процесора, топологію, пам’ять і повідомлений стан ISA. Воно не змінює регістри CPU, планування, affinity, напругу чи частоту.
- **Жодних операцій із драйверами або прошивкою.** Pytyliki не встановлює, не оновлює й не переналаштовує драйвери, не прошиває пристрої та не змінює їхню конфігурацію.
- **Жодної прихованої мережевої активності.** Основні діагностичні сценарії працюють локально й не надсилають автоматичну телеметрію. Для додаткових інтеграцій потрібні явний вибір і налаштування.
- **Обмежені навантаження.** Діагностичні та benchmark-сценарії використовують визначені обмеження входів, ітерацій або місткості. Вимірювання не є гарантією роботи в реальному часі.
- **Симуляція — не доступ до обладнання.** Контракти вбудованих регістрів і пам’яті використовують fake/test backend. Ці довідкові моделі не означають наявності фізичного MMIO/DMA backend або програматора прошивки.
- **Недовірені входи залишаються недовіреними.** Імпортовані профілі та досліджувані вихідні файли вважаються зовнішніми даними. Інструменти не встановлюються й не запускаються непомітно.

## Початок роботи

**Вимоги:** CMake 3.16+, компілятор C11 (MSVC, GCC або Clang) і Git.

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

Для Visual Studio та інших багатоконфігураційних генераторів виконувані файли розміщуються в `build/Release`. Одноконфігураційні генератори розміщують їх безпосередньо в `build`.

### Збірка із санітайзерами (GCC / Clang)

~~~sh
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
~~~

**Межі платформ:** CI репозиторію збирає та тестує ядро C11/CLI на хостованих Ubuntu і Windows, а також має окремий Linux job з ASan/UBSan. Win32 GUI збирається лише у Windows. У цьому README не заявляється сертифікація ARM64 або конкретні мінімальні версії Windows/Linux; для інших CPU/OS цілей потрібні окремі докази збірки й тестування.

## Можливості

### Обладнання та вимірювання

- **Діагностика процесора.** Ідентифікація CPU, логічна топологія, загальна й доступна пам’ять.
- **Перевірка наборів інструкцій.** Прапорці SSE, AVX, AVX2, AVX-512, AES і FMA, включно з перевіркою керованого ОС розширеного векторного стану там, де це застосовно.
- **Обмежені вимірювання.** Навантаження CPU, пам’яті та матриць із фіксованими параметрами, кількістю повторів, контрольними сумами й перевіркою цілісності.

### Пам’ять, числові інструменти й діагностика

- **Примітиви пам’яті.** Типізовані подання, зрізи з перевіркою переповнення, обмежені арени, контрольні точки rewind і пули фіксованих блоків.
- **Числові компоненти.** Нативні операції C11 для векторів, відстаней, геометрії та квадратичних форм.
- **Діагностика вихідного коду.** Перевірка структури джерела та синтаксису QCS без виконання або переписування досліджуваної програми.

### Embedded та нативна інтеграція

- **Embedded-довідник.** Перегляд профілів MCU, бюджетів пам’яті й стартових шаблонів. Приклади MMIO залишаються симуляцією, доки не буде поставлено окремий кваліфікований фізичний backend.
- **Апаратні контракти.** Дослідження обмежених областей RAM/MMIO, описів target, бар’єрів доступу, запитів clock/power і IRQ-диспетчеризації фіксованої місткості через fake/test backend.
- **20 нативних апаратних фреймворків.** Контракти адресних просторів, layout, DMA-дескрипторів, CPU/MMIO, IRQ, atomics, ABI, freestanding, capabilities та перевірки системи. Це C11 reference bridge із fake-backend тестами, а не фізичний стек драйверів і не завершений компілятор Pytyliki. Див. [специфікацію v1](docs/NATIVE_HARDWARE_FRAMEWORKS_V1.md).
- **Нативна взаємодія.** Інтеграція через версіонований C ABI з буферами сторони-виклику та явним вибором бібліотеки. Див. контракти інтеграції з Reaper та формату звіту.

## Для контрольованого дослідження

Pytyliki розділяє спостереження, планування та зміну стану. Виявлення процесора доступне лише для читання; результати benchmark описують одну машину під одним навантаженням і залежать від температури, режиму живлення та фонової активності. Це не універсальні рейтинги.

Низькорівневий апаратний контракт — модель меж, а не драйвер пристрою. Фізичні MMIO, DMA, програмування прошивки та привілейовані операції з target потребують окремих реалізацій для конкретного обладнання й явної авторизації.

## Досліджуйте інструментарій

[Огляд можливостей](docs/FEATURES.md) · [Архітектура](docs/ARCHITECTURE.md) · [Статистика benchmark](docs/BENCHMARK_STATISTICS.md) · [Embedded C](docs/EMBEDDED_C.md) · [Перевірка QCS](docs/QCS_NATIVE.md) · [Індекс документації](docs/README.md) · [Перші кроки](docs/ONBOARDING.md)

Для нативної інтеграції дивіться [інтеграцію з Reaper](docs/REAPER_INTEGRATION.md), [формат звіту](docs/REPORT_ENVELOPE.md), [межі безпеки й довіри](docs/SECURITY_AND_TRUST_BOUNDARIES.md) та [низькорівневі інженерні правила](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md).

## Простими словами

Pytyliki спостерігає за комп’ютером, записує доступні факти та запускає невеликі контрольовані тести. Вона не ремонтує, не розганяє, не переналаштовує й не оновлює машину. Benchmark — це один виміряний запуск, а не обіцянка для кожного комп’ютера. Новим читачам варто почати з [посібника для першого запуску](docs/ONBOARDING.md).

## Інженерні принципи й участь у розробці

Локальна робота за замовчуванням. Обмежені ресурси за задумом. Явні межі кожної апаратної взаємодії. Кожен результат має залишатися пояснюваним.

Перед пропозицією змін прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Про вразливості повідомляйте згідно з [SECURITY.md](SECURITY.md). Pytyliki поширюється за [ліцензією MIT](LICENSE).
