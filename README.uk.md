# Pytyliki

**Набір засобів діагностики процесора та відтворюваних вимірювань на C11.**

Pytyliki перевіряє можливості процесора хоста й виконує обмежені навантаження CPU, пам’яті та числових обчислень. Для кожного результату зберігаються характеристики машини, параметри запуску й контрольні дані. Інструментом можна користуватися через нативний CLI або настільний інтерфейс Pytyliki Workbench.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## Настільна програма

[**Завантажити Pytyliki Workbench — Windows x64**](https://github.com/Ivan-VHS/Pytyliki/releases)

Портативний реліз містить настільний інтерфейс і його нативний CLI-компонент. Теги версій v* запускають збирання ZIP-архіву та додають його до GitHub Release. Підтримуваний настільний шлях використовує цільовий адаптер C11 для профілю процесора й обмежених вимірювань; історична CLI з набором неузгоджених команд до нього не входить.

Зберіть нативну частину Workbench і запустіть інтерфейс із вихідного коду:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" desktop/pytyliki_desktop.py
~~~

## Можливості та обмеження

| Підсистема | Поточна відповідальність | Межа |
|---|---|---|
| Профіль процесора | Ідентифікатор, логічна топологія, пам’ять і заявлені ISA-можливості | Лише читання даних хоста |
| Набори вимірювань | Обмежені навантаження CPU, пам’яті та числових обчислень | Результати стосуються записаних машини й запуску |
| Формат звіту | Версіонований JSON pytyliki.report.v1 | Свідчення вимірювання, а не універсальний рейтинг |
| Примітиви пам’яті | Перевірені представлення, зрізи, арени й пули | Явні межі та час життя під контролем виклику |
| Діагностика джерел | Аналізує вихідний текст і видає діагностику | Не компілює, не запускає й приховано не переписує вхідні дані |
| Вбудовані приклади | Контракти MCU, регістрів і MMIO | Тестовий backend без доступу до фізичного пристрою |

Виявлення процесора не змінює регістри, частоту, напругу, прив’язку до ядер, планування, прошивку чи пристрої. Приклади MMIO та DMA є тестовими моделями й не звертаються до фізичного обладнання.

Історичний вихідний файл src/win_gui.c виключено зі збирання за замовчуванням: він використовує видалений інтерфейс src/dsp.h. Підтримуваний Pytyliki Workbench розташований у desktop/pytyliki_desktop.py та викликає перевірений нативний CLI для профілю процесора й обмежених вимірювань. Налаштування обладнання через нього не виконується.

## Потік даних

~~~text
процесор хоста
     |
     v
профіль лише для читання
     |
     +----> обмежені набори вимірювань
                    |
                    v
         статистика й контрольні суми
                    |
                    v
             pytyliki.report.v1
~~~

Вимірювання описує одну машину, збірку, навантаження та запуск. Порівнюючи результати, зберігайте параметри повторів. Звіт про ISA-можливості не доводить, що кожну вказану інструкцію було виконано.

## Вимоги

- CMake версії 3.16 або новішої.
- Компілятор C11: GCC, Clang або MSVC.
- Git.
- Python 3.10+ і Tkinter для настільного Workbench. Tkinter входить до стандартних дистрибутивів Python для Windows.
- Наразі окремий настільний пакет публікується для Windows.

## Збирання підтримуваного нативного Workbench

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

Окрему історичну програму з багатьма командами (src/cli.c) збережено для узгодження API; вона не входить до шляху випуску настільної версії. Не використовуйте її як backend Workbench.

## Команди Workbench

- --profile --json: звіт лише для читання про ідентифікатор CPU, пам’ять та ISA-можливості.
- --suite --repeat 1..10 --json: один прогрівальний прохід, потім обмежені тести CPU, пам’яті й матричних обчислень із контрольними сумами кожного запуску.
- Формат JSON використовує оболонку pytyliki.report.v1.


## Параметри збирання

| Параметр | Значення за замовчуванням | Призначення |
|---|---:|---|
| BUILD_TESTING | Типове значення проєкту | Налаштування тестових цілей |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Вмикає ASan і UBSan для GCC або Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Вмикає необов’язковий read-only адаптер Linux EDAC |
| PYTYLIKI_BUILD_LEGACY_WIN32_GUI | OFF | Вмикає застарілий вихідний файл Win32 GUI; він не є частиною підтримуваного Workbench |
| REAPER_SOURCE_DIR | Порожньо | Явний локальний checkout Reaper для необов’язкового мосту PytyRe |

Необов’язкові інтеграції із сусідніми репозиторіями автоматично не завантажуються. У разі їх увімкнення задайте довірений локальний шлях до вихідного коду.

## Архітектура та документація

- [Архітектура](docs/ARCHITECTURE.md)
- [Матриця можливостей і межі реалізації](docs/FEATURES.md)
- [Перше збирання й тлумачення результатів](docs/ONBOARDING.md)
- [Безпека та межі довіри](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Індекс документації](docs/README.md)
- [Участь у проєкті](CONTRIBUTING.md)

Pytyliki поширюється за ліцензією [Apache-2.0](LICENSE).

## Спільна візуальна система

Репозиторій використовує [колірну систему IVHS Triad 22](design-system/IVHS_COLOR_SYSTEM_V1.md). Перевірити канонічний набір із 22 кольорових токенів можна командою python design-system/validate_palette.py.

## Матеріали для нових учасників

- [Початок роботи](GETTING_STARTED.uk.md) — збирання, запуск і перевірка першого підтримуваного сценарію.
- [Поширені запитання](FAQ.uk.md) — відповіді на типові питання й опис меж проєкту.
