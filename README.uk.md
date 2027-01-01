<!-- Pytyliki README · Українська · top-tier repository identity v1 -->
<!-- Pytyliki / editorial README identity 2027 -->
<div align="center">
<img src="docs/brand/readme-cover-2027.svg" alt="Pytyliki editorial identity cover" width="100%" />
<h1>Pytyliki — робоче середовище процесора та систем на C11</h1>
<p><strong>Нативне середовище для виявлення обладнання, вимірювання обмежених навантажень і дослідження систем низького рівня.</strong></p>
<p><a href="README.md">English</a> · <a href="README.uk.md">Українська</a> · <a href="README.ru.md">Русский</a> · <a href="README.zh-CN.md">简体中文</a></p>
</div>

## Огляд

Pytyliki — це системне середовище на C11 для доступного лише для читання огляду процесора й пам’яті, контрольованих апаратних вимірювань, статичної діагностики коду та обмежених експериментів із пам’яттю. Воно дає змогу досліджувати низькорівневу поведінку, не перетворюючи огляд на адміністрування системи.

## Основні можливості

- Виявлення процесора, пам’яті та доступних наборів інструкцій без зміни стану системи.
- Обмежені навантаження CPU, пам’яті й матриць для локальних апаратно-залежних вимірювань.
- Статична діагностика коду без його виконання чи перезапису.
- Обмежені арени, контрольні точки та пули блоків для експериментів із пам’яттю.
- Версійований C ABI для явно налаштованих нативних інтеграцій.

## Робочий процес

Виявити обладнання → оглянути можливості → виконати обмежене навантаження → перевірити діагностику й вимірювання → зберегти відтворюваний запис.

## Швидкий старт

CMake 3.16+ і компілятор із підтримкою C11. Підтримуються робочі процеси з вихідним кодом для Windows і Linux; настільне середовище орієнтоване на Windows.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Вимоги

**Нативне ядро:** C11 · **Збирання:** CMake 3.16+ · **Цілі:** Windows і Linux (настільне середовище орієнтоване на Windows)

## Інженерні межі

Результати тестів залежать від обладнання, компілятора, параметрів збирання та навантаження; це не універсальний рейтинг. Аналіз вихідного коду не запускає досліджувану програму. Необов’язкові інтеграції Rust EDAC і Reaper вмикаються окремо під час конфігурації.

## Розподіл відповідальності

Середовище на C11 відповідає за низькорівневі апаратні операції. Reaper керує робочими процесами, політиками, контрактами доказів і автоматизацією.

## Документація

Документація та матеріали проєкту

- [Getting started](docs/GETTING_STARTED.md)
- [Architecture](docs/ARCHITECTURE_2.md)
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Security](docs/SECURITY.md)
- [Contributing](docs/CONTRIBUTING.md)
- [License](LICENSE)

## Збирання та тести

Налаштуйте конфігурацію, зберіть проєкт і запустіть нативний набір тестів:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Участь і ліцензія

Contributions should follow [CONTRIBUTING.md](docs/CONTRIBUTING.md). Security reports belong under the process documented in [SECURITY.md](docs/SECURITY.md). The repository is distributed under the terms in [LICENSE](LICENSE).

---

<sub>Maintained by [Ivan-VHS](https://github.com/Ivan-VHS). Project visuals describe the workbench and its documented workflows; measurements remain hardware-dependent.</sub>

## Візуальна айдентика та докази

Обкладинка є редакційним бренд-матеріалом, а не знімком інтерфейсу. Архітектурні схеми та діаграми процесів позначаються саме як схеми. Знімок програми публікується лише після фіксації конкретної збірки, коміту, платформи й умов захоплення; концепт-арт ніколи не видається за свідчення роботи програми.

---

> 见微知著，循证而行。
