![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

[CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml) · [Збирання Windows](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml) · C11 · Windows/Linux · MIT
**Розробник:** [Ivan-VHS](https://github.com/Ivan-VHS)

Pytyliki — модульна нативна робоча станція для виявлення характеристик процесора, планування обмежених навантажень, статичної діагностики коду, числових інструментів і локальної DSP. Застосунок Windows і CLI використовують спільне ядро C11.

## Реальний знімок Windows-застосунку

<p align="center"><img src="assets/screenshots/pytyliki-workstation.png" alt="Робоча станція Pytyliki у Windows" width="100%"></p>
<sub>Справжній знімок запущеного застосунку з desktop-build workflow, 1920×1080.</sub>

## Можливості

| Модуль | Поточні функції | Межа безпеки |
|---|---|---|
| CPU | модель, топологія, пам’ять, ISA/XCR0 і профілі процесорів | виявлення лише для читання |
| Тести | CPU, пам’ять, матриці та перевірене розбиття навантаження | обмежені локальні вимірювання |
| Код | статична діагностика та структуровані звіти | без збирання й виконання перевірюваного коду |
| DSP | PCM16 WAV, фільтрація, компресія, сатурація та вимірювання | локальні буфери; перевірка меж RIFF |
| Пам’ять | типізовані views, checked slices, арени та пули | фіксовані ліміти й перевірка діапазонів |
| Embedded C | профілі MCU, оцінки FLASH/SRAM та модель MMIO | лише симуляція й довідкові дані |
| Rules / APSIA / TRACE | поради щодо навантажень і походження вимірювань | докази, а не сертифікація |
| QCS | lexer, parser, AST і діагностика | лише синтаксичний аналіз |
| Interop | версійований C ABI v1 | явний вибір довіреної бібліотеки |

## Рух інтерфейсу та доступність

У Windows-інтерфейсі доступні **Motion Settings**. **Reduce Motion** вимикає стартовий перехід вікна, а **Eco / Low-CPU Visuals** пригнічує необов’язкові візуальні ефекти. **Sync to Transport / BPM** недоступний: Pytyliki не має транспорту проєкту чи джерела master-BPM. Налаштування зберігаються для поточного користувача; також враховуються системний параметр анімації Windows і змінна `UI_REDUCED_MOTION`. Докладніше: [контракт руху інтерфейсу](docs/UI_MOTION.md).

## Збирання та тести

Потрібні CMake 3.16+, компілятор C11 і Git.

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

Windows workflow збирає GUI та CLI, запускає CTest і публікує архів Windows x64. До архіву входять `pytyliki-gui.exe`, `pytyliki.exe`, `pytyliki-apsia.exe` та `pytyliki-metrics.exe`.

## Приклади CLI

```sh
pytyliki --profile
pytyliki --suite
pytyliki --systems
pytyliki --embedded profiles
pytyliki-metrics --demo

pytyliki --divide -17 5
pytyliki --partition 10000 8 256
pytyliki --partition-auto 10000 256
```

Плани розбиття детерміновані, обмежені й рекомендаційні. Вони описують неперервні діапазони робіт, але не запускають потоки, не змінюють CPU affinity і не обіцяють неперевірене прискорення.

## Каталоги

| Каталог | Записів |
|---|---:|
| Можливості системної мови | 66 |
| Профілі CPU / MCU / віртуальних ISA | 14 |
| Функції системної лабораторії | 33 |

[Можливості](docs/FEATURES.md) · [UI motion](docs/UI_MOTION.md) · [Архітектура](docs/ARCHITECTURE.md) · [Ділення та розбиття](docs/DIVISION_ENGINE.md) · [TRACE](docs/TRACE_MEASUREMENT_PROVENANCE.md) · [Індекс документації](docs/README.md)

[English](README.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md) · [Релізи](https://github.com/Ivan-VHS/Pytyliki/releases) · [MIT](LICENSE)

## DUCK CORE // README та Motion Suite

Спільний візуальний орієнтир для інтерактивних демонстрацій і UI-документації містить три палітри: **Pond Noir** (темне полотно за замовчуванням), **Golden Reed** (теплі контрастні акценти) та **Arctic Glacier** (холодні блакитні й ціанові акценти). Використовуються семантичні токени полотна, поверхонь, меж, тексту, акцентів і фокуса; компоненти не повинні задавати неузгоджені кольори напряму.

Рух має зрозумілу ієрархію: стримана spring-крива для змістовної появи й зворотного зв’язку, плавна крива для звичайних переходів, а пресети Zen / Hyper — лише там, де застосунок справді надає такі параметри. Паралакс, плаваюча геометрія та ripple-ефекти декоративні й необов’язкові: вони не передають важливу інформацію та не блокують введення. `reduced-motion` має пріоритет над будь-яким режимом і вимикає декоративний рух.

**Доступність і адаптивність:** читабельний контраст, помітний клавіатурний фокус, зручні для дотику елементи керування, передбачувані стани active/disabled і коректне компонування на вузьких екранах. Анімація не повинна зсувати вміст або ускладнювати керування.

Це візуальний орієнтир DUCK CORE, а **не твердження**, що кожна тема, анімація чи настройка вже є в усіх застосунках. Пріоритет мають фактична реалізація та контракт проєкту: [контракт руху інтерфейсу](docs/UI_MOTION.md).

<!-- VISUAL-DOCS:BEGIN -->
## Візуальна мапа архітектури

![Мапа Pytyliki: спільне ядро C11, модулі робочої станції, CLI та Windows GUI](assets/visual-documentation-map.svg)

Це архітектурна ілюстрація, а не знімок запущеного застосунку. Справжній знімок Windows вище залишається візуальним підтвердженням інтерфейсу. Правила SVG, знімків, типографіки, Markdown, діаграм і рендерингу: [візуальна документація](docs/VISUAL_DOCUMENTATION.md).
<!-- VISUAL-DOCS:END -->


## Motion Constitution v2026

Спільний контракт інтерфейсу — [Motion Constitution v2026](docs/MOTION_CONSTITUTION_V2026.md). Він визначає єдину лексику пружинних і швидких кривих, діапазон масштабу 0,4×–2,2×, пріоритет системного Reduce Motion, теми, стенд 2×2/фокус-сцену та правила достовірної SVG/Canvas-телеметрії. Фактичну поведінку Win32 описує [контракт руху інтерфейсу](docs/UI_MOTION.md). Наразі Pytyliki має збережувані налаштування руху та стриманий стартовий перехід; графіки мають використовувати реальні вимірювання процесора. Керування розгоном і запис напруги не підтримуються.

## Спільна мапа motion-архітектури

<p align="center"><img src="assets/motion-constitution-v2026.svg" alt="Motion Constitution v2026 — мапа чотирьох доменів" width="100%"></p>

Це спільна архітектурна схема 2×2, а не знімок запущеного застосунку. Вона розділяє наявні функції продуктів і недоступні/заплановані можливості.
