# Pytyliki

<!-- README_LANGUAGE_SWITCHER -->
**Мови:** [English](README.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md) · [Українська](README.uk.md)
<!-- /README_LANGUAGE_SWITCHER -->
> Мапа проєктів: [єдиний каталог проєктів Ivan-VHS](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_INDEX.md).

> **Product system:** [PRODUCT_SYSTEM.md](PRODUCT_SYSTEM.md)

**Головний центр застосунку:** [Control Center](control-center/) · [Карта системы](CONTROL_CENTER.md).


![Pytyliki unified UI/UX hero](docs/uiux/hero.svg)

![Знімок інтерфейсу нативного Pytyliki Workbench](assets/screenshots/pytyliki-workstation.png)

> Попередній перегляд поточного інтерфейсу Workbench.

**Єдиний UI/UX 2026:** спільні компоненти, доступність і правила руху; [специфікація UX із 50 шаблонів](docs/UTKA_UNIFIED_UI_UX_2026.md) (каталог дизайну, не підтвердження реалізації).


**Набір діагностики процесора та відтворюваних вимірювань на C11.**

Pytyliki перевіряє можливості процесора хоста й запускає обмежені CPU-, memory- та числові навантаження. Він фіксує характеристики машини, параметри запуску та докази результатів. Працювати можна через нативний CLI або настільний інтерфейс Pytyliki Workbench.

Pytyliki — локальна робоча станція для дослідження процесорних систем на основі нативного ядра C11. Вона перетворює виявлення характеристик машини, обмежені вимірювання та аналіз вихідного коду на структуровані результати, які можна повторити, порівняти й перевірити.


## Настільний застосунок

[**GitHub Releases — готовий Windows-пакет ще не опубліковано**](https://github.com/Ivan-VHS/Pytyliki/releases)

Workflow `desktop-build.yml` налаштований збирати настільний робочий інструмент і його нативний CLI за тегами версій (`v*`). Перевірена 22.12.2026 сторінка Releases містить лише `preview-2026-12-04` без вкладених бінарних файлів, тому готовий Windows ZIP поки недоступний. Використовуйте збирання з вихідного коду нижче. Підтримуваний desktop-шлях використовує спеціалізований адаптер C11 для профілю процесора й обмежених API вимірювань; непогоджений історичний CLI з усіма командами до нього не входить.

Зберіть нативну основу робочого інструмента та запустіть настільний інтерфейс із вихідного коду:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" --add-data "catalogs/workbench-capabilities.v1.json;catalogs" --add-data "tools/memory_insights.py;tools" desktop/pytyliki_desktop.py
~~~

## Можливості та межі

| Підсистема | Поточна відповідальність | Межа |
|---|---|---|
| Профіль процесора | Ідентифікація, логічна топологія, пам’ять і заявлені можливості ISA | Лише читання даних хоста |
| Набори вимірювань | Обмежені CPU-, memory- та числові навантаження | Результати стосуються зафіксованого хоста й запуску |
| Формат звіту | Версіонований JSON pytyliki.report.v1 | Запис доказів, а не універсальний рейтинг |
| Примітиви пам’яті | Перевірені views, slices, arenas і pools | Явні межі та життєвий цикл під контролем виклику |
| Діагностика коду | Перевірка вихідного коду та звіти про діагностику | Не компілює, не запускає й не переписує вхідні дані непомітно |
| Вбудовані приклади | Контракти MCU, регістрів і MMIO | Тестовий backend; без доступу до фізичних пристроїв |

Виявлення характеристик процесора не змінює регістри, частоти, напругу, affinity, планування, firmware чи пристрої. Вбудовані приклади MMIO та DMA є тестовими моделями й не звертаються до фізичного обладнання.

Підтримуваний Pytyliki Workbench розташований у desktop/pytyliki_desktop.py: він викликає перевірений нативний CLI для огляду процесора й обмежених вимірювань та не налаштовує обладнання.

## Потік даних

~~~text
host processor
     |
     v
read-only profile
     |
     +----> bounded measurement suites
                    |
                    v
             statistics + checksums
                    |
                    v
             pytyliki.report.v1
~~~

Вимірювання є доказом для конкретного хоста, збірки, навантаження та запуску. Під час порівняння зберігайте параметри повторів. Звіт про можливості ISA не доводить, що кожну зазначену інструкцію було виконано.

## Вимоги

- CMake версії 3.16 або новішої.
- Компілятор C11: GCC, Clang або MSVC.
- Git.
- Python 3.10+ і Tkinter для настільного робочого інструмента (Tkinter входить до стандартних дистрибутивів Python для Windows).
- Windows є поточною платформою для автономного desktop-пакета.

## Збирання підтримуваного нативного робочого інструмента

Windows із MSVC:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
.\build\Release\pytyliki-workbench-cli.exe --profile --json
.\build\Release\pytyliki-workbench-cli.exe --suite --repeat 3 --json
~~~

Linux із GCC або Clang:

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --target pytyliki-workbench-cli
./build/pytyliki-workbench-cli --profile --json
./build/pytyliki-workbench-cli --suite --repeat 3 --json
~~~

Окремий історичний виконуваний файл із багатьма командами (`src/cli.c`) збережено для узгодження API; він не використовується в desktop-релізі. Не застосовуйте його як backend робочого інструмента.

## Команди Workbench

- `--profile --json`: звіт лише для читання про ідентифікацію CPU, пам’ять і можливості ISA.
- `--suite --repeat 1..10 --json`: один прогрівальний прохід, потім обмежені CPU-, memory- та матричні вимірювання з контрольними сумами кожного запуску.
- JSON-вивід використовує контейнер `pytyliki.report.v1`.


## Параметри збирання

| Параметр | Типове значення | Призначення |
|---|---:|---|
| BUILD_TESTING | Типове для проєкту | Налаштувати тестові цілі |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Увімкнути ASan і UBSan для GCC або Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Увімкнути додатковий read-only адаптер Linux EDAC |
| REAPER_SOURCE_DIR | Порожньо | Явний локальний checkout Reaper для додаткового мосту PytyRe |

Необов’язкові інтеграції сусідніх проєктів не завантажуються автоматично. Для їх увімкнення вкажіть довірений локальний шлях до вихідного коду.

## Архітектура та документація

- [Архітектура](docs/ARCHITECTURE.md)
- [Матриця можливостей і межі реалізації](docs/FEATURES.md)
- [Перша збірка та інтерпретація результатів](docs/ONBOARDING.md)
- [Безпека та межі довіри](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Індекс документації](docs/README.md)
- [Єдиний стандарт документації](docs/UNIFIED_DOCUMENTATION_STANDARD.md)
- [Керування документацією](docs/DOCUMENTATION_CONTROL.md)
- [Участь у розробці](CONTRIBUTING.md)

Pytyliki поширюється за ліцензією [Apache-2.0](LICENSE).

## Спільна візуальна система

Цей репозиторій використовує [колірну систему IVHS Triad 22](design-system/IVHS_COLOR_SYSTEM_V1.md). Перевірте канонічний контракт із 22 кольорових токенів командою `python design-system/validate_palette.py`.


## Матеріали для нових учасників

- [Початок роботи](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [Поширені запитання](FAQ.md) — answers to common beginner questions and project boundaries.

## Мовний frontend Pytyliki Core

Репозиторій містить перший обмежений, function-first frontend вихідного коду Pytyliki Core. Він перевіряє явні сигнатури функцій, вбудовані типи, ефекти, ациклічні виклики, порядок атомарних операцій, сталі бітові діапазони та обмежену генерацію даних під час компіляції.

Це bootstrap-парсер і type checker, **а не повноцінний нативний компілятор чи runtime**. Профіль апаратного компонування KREMNIY залишається окремим. Див. [специфікацію Function-first Core v1](docs/PYTYLIKI_FUNCTION_FIRST_CORE_V1.md), [приклад коду](examples/function-first/core_primitives.ptl) і [межі зрілості мови](docs/FEATURES.md).

## Встановлення Workbench і пакетів

Із кореня репозиторію:

```sh
python .ivhs-package-manager/installer.py
python .ivhs-package-manager/installer.py list
python .ivhs-package-manager/installer.py install <package-id> --target ~/Applications/Pytyliki
python .ivhs-package-manager/installer.py verify --target ~/Applications/Pytyliki
```

Інсталятор розміщує пакети в `~/Applications/Pytyliki/<package-id>` і не запускає програми автоматично. Використовуй ID з виводу `list`. Докладніше: [інструкція інсталятора](.ivhs-package-manager/README.md) і [каталог пакетів](.ivhs-package-manager/catalog.json).

## Склад постачання та технічні межі

| Поверхня | Доступний обсяг | Важлива межа |
|---|---|---|
| C11 core і CLI | Інвентаризація процесора, обмежені workloads, звіти й native utilities | Вимірювання описують одну машину та один запуск, а не універсальний рейтинг |
| Windows desktop | Нативна Win32 workstation | GUI працює лише у Windows |
| Linux / Windows | Збирання й тестування core/CLI | Інші CPU та ОС потребують окремої перевірки |
| Надійність і розміщення | Read-only evidence та явно запитуване зворотне розміщення поточного потоку | Немає глобального вимкнення CPU або постійного системного налаштування |
| Embedded/hardware models | Типізовані контракти, оцінки й fake/test backends | Немає фізичного MMIO/DMA backend, прошивальника чи інсталятора драйверів |
| Kaskad K3 calculator | Канонічне форматування та перевірена signed arithmetic | Нативний калькулятор обмежений signed int64, не довільною точністю |

Виявлення процесора залишається read-only. AETHER API додає read-only телеметрію живлення хоста та явно вмикану affinity lease лише для поточного потоку. Вона не змінює напругу, частоту, firmware або стан інших процесів.

## AETHER-2X: живлення хоста та affinity потоку

Нативний зріз містить спільний telemetry ABI (`0x00040200`), read-only збирання даних про батарею/джерело живлення й online CPU, обмежені рішення Eco/Survival/Quiet та зворотну affinity lease поточного потоку.

```sh
pytyliki-aetherctl --snapshot --json
```

Контекст політики передається викликачем: недавня взаємодія, аудіо/мережа, температура й прогноз простою. Закріплення потоку виконується лише за явним запитом: CPU обирається з довірених даних топології, а lease відновлюється в тому самому потоці.

## Єдині профілі збирання та тестування

Для CMake 3.20+ повний C11 Workbench і набір CTest використовують узгоджений preset:

```sh
cmake --preset release
cmake --build --preset release --parallel 2
ctest --preset release
```

Для AddressSanitizer і UndefinedBehaviorSanitizer у GCC/Clang використовуй preset `sanitized`. Прямі команди CMake залишаються доступними для версій 3.16–3.19.

Windows / MSVC:

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

Linux / GCC або Clang:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Потрібні CMake 3.16+, GCC/Clang/MSVC, Git; для desktop Workbench — Python 3.10+ і Tkinter. Windows є налаштованою ціллю standalone desktop-пакета, але готовий Windows binary поки не опубліковано в Releases.

## Як правильно читати вимірювання

Результат benchmark належить конкретній машині, збірці, конфігурації та моменту часу. Температура, енергополітика, фонові процеси, тиск на пам'ять і параметри навантаження впливають на результат. Порівнюй сумісні запуски та зберігай checksums і integrity flags.

- `--profile --json`: ідентичність CPU, пам'ять і можливості ISA.
- `--suite --repeat 1..10 --json`: один прогрів, далі обмежені CPU-, memory- та matrix-вимірювання.
- `--suite --repeat 1..10 --affinity-group N --affinity-cpu N --json`: запуск на CPU з дозволеного набору поточного потоку з подальшим відновленням попередньої affinity.
- JSON використовує версійований envelope `pytyliki.report.v1`.

## Перевірка апаратної платформи хоста

Збирання qualification tool:

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --target pytyliki-hardware-check
.\build\Release\pytyliki-hardware-check.exe --json
```

Linux:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel --target pytyliki-hardware-check
./build/pytyliki-hardware-check --json
```

За замовчуванням виконується 5 млн CPU-ітерацій, 8 MiB private heap і два проходи читання/запису. Параметри можна змінити через `--iterations N`, `--memory-mib 1..64` і `--passes 1..32`. Необов'язковий `--pin-cpu N` змінює affinity лише поточного потоку й відновлює її перед завершенням. Це активна перевірка навантаження хоста, а не сертифікація фізичних DIMM; вона не звертається до MMIO, DMA, MSR, firmware або керування напругою/частотою.

## Параметри збирання та документація

| Параметр | Типове значення | Призначення |
|---|---:|---|
| `BUILD_TESTING` | значення проєкту | Налаштування тестових targets |
| `PYTYLIKI_ENABLE_SANITIZERS` | `OFF` | ASan та UBSan для GCC/Clang |
| `PYTYLIKI_ENABLE_RUST_EDAC` | `OFF` | Необов'язковий read-only Linux EDAC adapter |
| `REAPER_SOURCE_DIR` | порожньо | Локальний Reaper checkout для необов'язкового PytyRe bridge |

Документи: [архітектура](docs/ARCHITECTURE.md), [Embedded C Workbench v1](docs/EMBEDDED_WORKBENCH_V1.md), [апаратна кваліфікація](docs/HARDWARE_QUALIFICATION_V1.md), [перший запуск](docs/ONBOARDING.md), [межі безпеки](docs/SECURITY_AND_TRUST_BOUNDARIES.md), [федеративний toolchain](docs/VHS_FEDERATED_TOOLCHAIN.md), [матриця можливостей](docs/FEATURES.md).

Pytyliki поширюється за [Apache-2.0](LICENSE). Перед зміною C ABI, вимірювань або benchmark-контрактів прочитай [CONTRIBUTING.md](CONTRIBUTING.md).
