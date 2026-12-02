![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

[CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml) · [Сборка Windows](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml) · C11 · Windows/Linux · MIT
**Разработчик:** [Ivan-VHS](https://github.com/Ivan-VHS)

Pytyliki — модульная нативная рабочая станция для обнаружения характеристик процессора, планирования ограниченных нагрузок, статической диагностики исходников, численных инструментов и локальной DSP. Windows-приложение и CLI используют общее ядро C11.

## Реальный снимок Windows-приложения

<p align="center"><img src="assets/screenshots/pytyliki-workstation.png" alt="Рабочая станция Pytyliki под Windows" width="100%"></p>
<sub>Реальный снимок запущенного приложения из desktop-build workflow, 1920×1080.</sub>

## Возможности

| Модуль | Текущие функции | Граница безопасности |
|---|---|---|
| CPU | модель, топология, память, ISA/XCR0 и профили процессоров | обнаружение только для чтения |
| Тесты | CPU, память, матрицы и проверенное разбиение нагрузки | ограниченные локальные измерения |
| Исходники | статическая диагностика и структурированные отчёты | без сборки и запуска проверяемого кода |
| DSP | PCM16 WAV, фильтрация, компрессия, сатурация и метering | локальные буферы; проверка границ RIFF |
| Память | типизированные views, checked slices, арены и пулы | фиксированные лимиты и проверка диапазонов |
| Embedded C | профили MCU, оценки FLASH/SRAM и модель MMIO | только симуляция и справочные данные |
| Rules / APSIA / TRACE | рекомендации по нагрузкам и происхождение измерений | доказательная база, не сертификация |
| QCS | lexer, parser, AST и диагностика | только синтаксический анализ |
| Interop | версионированный C ABI v1 | явный выбор доверенной библиотеки |

## Движение интерфейса и доступность

В Windows-интерфейсе доступны **Motion Settings**. **Reduce Motion** отключает стартовый переход окна, а **Eco / Low-CPU Visuals** подавляет необязательные визуальные эффекты. **Sync to Transport / BPM** недоступен: в Pytyliki нет транспорта проекта или источника мастер-BPM. Настройки сохраняются для текущего пользователя; также учитываются системный параметр анимации Windows и переменная `UI_REDUCED_MOTION`. См. [контракт движения интерфейса](docs/UI_MOTION.md).

## Сборка и тесты

Требуются CMake 3.16+, компилятор C11 и Git.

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

Windows workflow собирает GUI и CLI, запускает CTest и публикует архив Windows x64. В архив входят `pytyliki-gui.exe`, `pytyliki.exe`, `pytyliki-apsia.exe` и `pytyliki-metrics.exe`.

## Примеры CLI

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

Планы разбиения детерминированы, ограничены и носят рекомендательный характер. Они описывают непрерывные диапазоны работ, но не создают потоки, не меняют CPU affinity и не обещают неподтверждённое ускорение.

## Каталоги

| Каталог | Записей |
|---|---:|
| Возможности системного языка | 66 |
| Профили CPU / MCU / виртуальных ISA | 14 |
| Функции системной лаборатории | 33 |

[Функции](docs/FEATURES.md) · [UI motion](docs/UI_MOTION.md) · [Архитектура](docs/ARCHITECTURE.md) · [Деление и разбиение](docs/DIVISION_ENGINE.md) · [TRACE](docs/TRACE_MEASUREMENT_PROVENANCE.md) · [Индекс документации](docs/README.md)

[English](README.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md) · [Релизы](https://github.com/Ivan-VHS/Pytyliki/releases) · [MIT](LICENSE)

## DUCK CORE // README и Motion Suite

Общий визуальный ориентир для интерактивных демонстраций и UI-документации включает три палитры: **Pond Noir** (тёмный холст по умолчанию), **Golden Reed** (тёплые контрастные акценты) и **Arctic Glacier** (холодные голубые и циановые акценты). Используются семантические токены холста, поверхностей, границ, текста, акцентов и фокуса; компоненты не должны задавать несогласованные цвета напрямую.

Движение следует понятной иерархии: сдержанная spring-кривая для осмысленного появления и обратной связи, плавная кривая для обычных переходов, а пресеты Zen / Hyper — только там, где приложение действительно предоставляет такие настройки. Параллакс, плавающая геометрия и ripple-эффекты декоративны и необязательны: они не передают важную информацию и не блокируют ввод. `reduced-motion` имеет приоритет над любым режимом и отключает декоративное движение.

**Доступность и адаптивность:** читаемый контраст, заметный клавиатурный фокус, удобные для касания элементы управления, предсказуемые состояния active/disabled и корректное перестроение узких экранов. Анимация не должна сдвигать содержимое или мешать управлению.

Это визуальный ориентир DUCK CORE, а **не утверждение**, что каждая тема, анимация или настройка уже есть во всех приложениях. Приоритет имеют фактическая реализация и контракт проекта: [контракт движения интерфейса](docs/UI_MOTION.md).

<!-- VISUAL-DOCS:BEGIN -->
## Визуальная карта архитектуры

![Карта Pytyliki: общее ядро C11, модули рабочей станции, CLI и Windows GUI](assets/visual-documentation-map.svg)

Это архитектурная иллюстрация, а не снимок работающего приложения. Реальный снимок Windows выше остаётся визуальным подтверждением интерфейса. Правила SVG, скриншотов, типографики, Markdown, диаграмм и рендеринга: [визуальная документация](docs/VISUAL_DOCUMENTATION.md).
<!-- VISUAL-DOCS:END -->


## Motion Constitution v2026

Общий контракт интерфейса — [Motion Constitution v2026](docs/MOTION_CONSTITUTION_V2026.md). Он определяет единый словарь пружинных и быстрых кривых, диапазон масштаба 0,4×–2,2×, приоритет системного Reduce Motion, темы, стенд 2×2/фокус-сцену и правила достоверной SVG/Canvas-телеметрии. Фактическое поведение Win32 описано в [контракте движения интерфейса](docs/UI_MOTION.md). Сейчас Pytyliki предоставляет сохраняемые настройки движения и сдержанный стартовый переход; графики должны использовать реальные измерения процессора. Управления разгоном и записи напряжения нет.

## Общая карта motion-архитектуры

<p align="center"><img src="assets/motion-constitution-v2026.svg" alt="Motion Constitution v2026 — карта четырёх доменов" width="100%"></p>

Это общая архитектурная схема 2×2, а не снимок работающего приложения. На ней разделены существующие функции продуктов и недоступные/планируемые возможности.
