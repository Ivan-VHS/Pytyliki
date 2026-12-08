# Pytyliki — C11 робоча станція процесорних систем і діагностики обладнання

Pytyliki — робоче середовище на C11 для розробників, яким потрібно досліджувати комп’ютер, вимірювати обмежені навантаження та зберігати відтворювані результати. Воно поєднує нативне ядро й CLI з даними про топологію CPU, ISA, пам’ять і числову діагностику, а також окремий Windows desktop.

## Система під збільшенням

**Спостерігай → Вимірюй → Пояснюй.** Pytyliki призначена для повторюваних локальних вимірювань, а не для універсальних рейтингів обладнання.

- Визначення моделі процесора, логічної топології, пам’яті та доступних ISA.
- Обмежені CPU-, memory- і numerical workloads із повтореннями та checksum.
- JSON-звіти pytyliki.report.v1 для подальшого аналізу.
- Перевірка вихідного коду й діагностики без прихованого запуску зовнішніх інструментів.
- Переносне ядро C11 і CLI; Win32 workstation є окремою desktop-ціллю.

## Інженерія з прозорими межами

Pytyliki працює в режимі читання щодо процесора та прошивки:

- Не змінює регістри CPU, affinity, планування, напругу чи частоту.
- Не встановлює драйвери, не прошиває firmware і не змінює налаштування пристроїв.
- Приклади MMIO, регістрів і DMA використовують fake/test backends, а не фізичний доступ до обладнання.
- Результати залежать від машини, збірки, умов і навантаження; вони не є гарантіями реального часу чи універсальним рейтингом.
- ARM64 та неперевірені платформи не заявляються як сертифіковані.

## Початок роботи

**Вимоги:** CMake 3.16+, компілятор C11 (MSVC, GCC або Clang) та Git.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
~~~

### Windows (MSVC)

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## Можливості

- **CPU:** ідентифікація процесора, топологія, ISA та перевірки extended-state ОС.
- **Benchmarks:** повторювані серії, warm-up, checksums та integrity reporting.
- **Memory:** обмежені діагностики розподілу та memory workloads.
- **Numerics:** арифметичні інструменти з явними межами представлення.
- **Reports:** структуровані JSON-конверти з версійованими схемами.
- **Developer tools:** інспекція вихідного коду, діагностика, trace та hardware-lab workflows.

## Збирання та перевірка

На GCC або Clang можна ввімкнути AddressSanitizer і UndefinedBehaviorSanitizer через опцію PYTYLIKI_ENABLE_SANITIZERS. Поточні CI та native desktop badges ведуть до актуальних workflow. Останній перевірений mainline запуск 2026-12-08 показував помилку C11 CI та desktop build, тоді як CodeQL завершився успішно. Win32 screenshot workflow також завершився помилкою під час збірки GUI; збережений скриншот не є новим capture.

## Досліджуйте інструментарій

- [Початок роботи](docs/ONBOARDING.md) · [Матриця можливостей](docs/FEATURES.md)
- [Архітектура](docs/ARCHITECTURE.md) · [Межі безпеки й довіри](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Backend Runtime v1](docs/BACKEND_RUNTIME_V1.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md)
- [Engineering governance](docs/ENGINEERING_GOVERNANCE_V1.md) · [Індекс документації](docs/README.md)

## Принципи розробки

Вимірюй лише те, що інструмент справді може спостерігати. Обмежуй кожне навантаження. Зберігай умови й checksums разом із результатами. Відрізняй симульовані апаратні контракти від фізичного доступу.

Перед зміною C ABI, числової поведінки або benchmark-контрактів прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Ліцензія Pytyliki — [Apache-2.0](LICENSE).