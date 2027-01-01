<!-- LANG:en -->
## Extended engineering field guide

This appendix is a maintainer reference for **{{PROJECT}}**. It expands the project-specific contract above; it does not claim that a planned feature already exists. A capability is current only when its implementation, tests and documentation agree. Treat every statement as a claim that must be traceable to code, configuration, a reproducible command or a captured result.

### How to read status

Use precise language. **Implemented** means code exists on the default branch; **verified** means the named check passed on the stated revision and environment; **experimental** means behavior or compatibility is still bounded; **planned** means no implementation claim is made. A passing host test is not proof of a freestanding target, a graphical session or a production deployment. State the exact lane that was checked.

### Architecture and ownership

Give every responsibility one primary owner. Keep policy, orchestration, domain rules, native execution, adapters and presentation separate where their trust or lifecycle differs. Public boundaries need a version, an input contract, an output contract, an error model and a compatibility rule. Cross-module calls must not quietly bypass the documented owner. When a boundary changes, update its consumer contract and its verification at the same time.

### Inputs, data and state

Treat files, network responses, user input, manifests and external tool output as untrusted until parsed and validated. Validate type, encoding, size, depth, numeric range and path semantics before performing side effects. Give persistent formats explicit versions. State transitions must be named and reviewable; describe what happens on restart, interruption, duplicate requests, partial writes and concurrent access. Prefer atomic updates and bounded recovery over silent repair.

### Failure behavior

Errors are part of the product contract. Give stable diagnostics to failures that users or automation need to recognize. Preserve the original cause, identify the affected resource and tell the operator the safe next action. Do not convert an unknown error into success, do not swallow failed cleanup, and do not retry a non-idempotent operation without a request identity or equivalent guard. A cancelled task must stop producing side effects after cancellation is acknowledged.

### Security and privacy

Use least privilege. Separate inspection from mutation, preview from execution, and a validated plan from permission to perform it. Destructive or remote actions require an explicit authorization path. Bound archives, parsers, decompression, recursion, output volume, time and memory. Never commit tokens, private keys, personal data or unredacted local paths. Logging should be useful without copying secrets or private payloads into long-lived records. Document what stays local and what crosses a process or network boundary.

### Reproducibility and evidence

A reproducible result names the source revision, build configuration, toolchain, platform, relevant inputs, parameters and command. For randomized or simulation workflows, record the seed and the clock model. For benchmarks, record the host and avoid universal rankings from one run. For release artifacts, retain checksums, manifests and provenance. A screenshot is evidence only when it is captured from a named running build and can be tied to its revision and environment; a diagram or concept render must be labelled as such.

### Performance and resource discipline

Set explicit budgets for memory, CPU, I/O, latency, startup time and retained data. Every unbounded loop, queue, cache, archive and recursive traversal needs a limit or a justified streaming strategy. Measure before optimizing, keep workloads stable, and compare like-for-like builds. Report warm-up, variance and the measurement environment. A fast microbenchmark does not prove application responsiveness, and a successful build does not prove runtime performance.

### Compatibility and integration

List the supported operating systems, architectures, compilers, runtimes and external tools. Distinguish required dependencies from optional integrations. Version contracts and define migration behavior before changing persistent formats or public interfaces. A compatibility adapter must reject unsupported inputs clearly; it must not silently reinterpret them. If a provider is optional, the core path should remain understandable and testable without it.

### Verification strategy

Use the narrowest test that can prove a claim, then add broader evidence where integration risk requires it. Unit tests check local rules; contract tests check boundaries; integration tests check real adapters; acceptance tests check user-visible outcomes; regression tests preserve previously fixed behavior. Static analysis, fuzzing, sanitizers and runtime tests answer different questions. Name each command and its scope. Never describe a partial suite as the complete project test suite.

### Interface quality and accessibility

A finished interface covers more than its default screen. Specify loading, empty, error, disabled, success, interrupted and permission-denied states. Preserve keyboard access, visible focus, readable contrast, meaningful labels, scalable layout and localization. Do not use decoration as a substitute for hierarchy. Screenshots should show a real state with enough context to understand the task; they must not hide errors, exaggerate capabilities or use fabricated telemetry.

### Release and change discipline

A release candidate needs a version, a change summary, a build recipe, tests, artifact inventory, checksums and known limitations. Keep signing separate from building; signing secrets belong only in the release environment. Record whether optional credentials or integrations were skipped. For a migration, describe the old format, the new format, the rollback path and the compatibility window. Do not label an artifact stable merely because it was uploaded.

### Review and contribution

Make changes small enough to review, but complete enough to prove. A pull request should explain the user or maintainer problem, the chosen boundary, compatibility impact, risk, tests and evidence. Update documentation with behavior changes. Keep generated files reproducible and explain their source. Remove obsolete examples only after references and consumers are migrated. Reviewers should be able to trace each important claim to a changed file or an executed check.

### Documentation and maintenance

Treat documentation as an interface. Use stable headings, working relative links, explicit prerequisites and commands that start from a stated directory. Mark platform-specific steps. Separate current behavior from proposals and historical notes. When a command fails, give the likely cause and the next diagnostic step rather than promising a universal fix. Keep the README focused on orientation; link to deeper guides for exhaustive detail.

### Visual evidence policy

Brand covers are identity artwork. Architecture illustrations are diagrams. Interface concepts are prototypes. Only a captured application frame from a real build is a screenshot. Keep these categories separate in filenames, alt text and captions. A published capture should note application version, commit, OS, rendering or media backend, sample data and capture date. Do not publish secrets, private customer data or a fabricated state.

### Maintainer hand-off

A new maintainer should be able to find the canonical entry point, run the smallest meaningful check, locate the architecture map, understand the security boundary, reproduce a reported failure and identify the next safe change. If any of these steps depends on private knowledge, add the missing explanation or a script that makes the operation repeatable. A project is not maintainable merely because its code compiles on one developer machine.

### Operating principle

Prefer explicit contracts over folklore, measurements over adjectives, evidence over confidence and recoverable behavior over hidden magic. Keep the repository honest: implemented work is described as implemented, uncertain work is labelled as uncertain, and missing evidence is recorded as missing. This field guide is a quality standard for ongoing work, not a certificate that every item is already satisfied.

### Control catalogue


#### 01. Mission and non-goals

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 02. Capability maturity

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 03. Source of truth

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 04. Module ownership

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 05. Public API

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 06. Internal API

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 07. Data model

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 08. Schema versioning

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 09. Serialization format

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 10. Input parsing

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 11. Input validation

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 12. Default values

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 13. Resource limits

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 14. Numeric bounds

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 15. Filesystem paths

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 16. Permission model

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 17. State machine

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 18. Lifecycle transitions

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 19. Concurrency

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 20. Locking strategy

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 21. Cancellation

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 22. Retry policy

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 23. Deadlines and timeouts

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 24. Deterministic ordering

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 25. Seed management

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 26. Clock sources

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 27. Randomness

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 28. Persistence

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 29. Atomic writes

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 30. Recovery

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 31. Rollback

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 32. Error taxonomy

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 33. Diagnostic codes

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 34. Logging policy

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 35. Privacy boundaries

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 36. Secret handling

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 37. Least privilege

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 38. Sandbox policy

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 39. External dependencies

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 40. Dependency pinning

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 41. Toolchain discovery

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 42. Environment capture

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 43. Reproducible builds

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 44. Artifact manifest

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 45. Checksums

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 46. Signatures

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 47. Provenance

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 48. Unit tests

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 49. Integration tests

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 50. Acceptance tests

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 51. Regression tests

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 52. Fuzz testing

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 53. Static analysis

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 54. Dynamic analysis

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 55. Test fixtures

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 56. Golden files

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 57. Coverage claims

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 58. Performance budgets

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 59. Startup latency

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 60. Throughput

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 61. Memory budget

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 62. CPU budget

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 63. I/O budget

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 64. Platform support

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 65. Architecture support

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 66. ABI stability

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

#### 67. Backwards compatibility

Define the owner, accepted inputs, produced outputs, supported states and explicit non-goals. Keep the contract beside the implementation and link a test that checks it.

#### 68. Migration path

Validate untrusted input before side effects. Apply size, time, path and permission bounds; require explicit authorization for destructive or remote actions; fail closed when authority is missing.

#### 69. Deprecation policy

Name the observable acceptance signal and keep its test deterministic. Record the command, environment and outcome; a green unit test does not certify a different integration or release lane.

#### 70. Localization

Specify state transitions, idempotency, concurrency, cancellation and recovery. Never infer completion from a request being accepted; reconcile the final state with the authoritative source.

#### 71. Accessibility

Set a measurable budget and name the measurement environment. Avoid unbounded queues, caches and recursion; report variance and compare only equivalent builds and workloads.

#### 72. Keyboard navigation

List supported platforms, toolchains and versions. Define compatibility, migration and deprecation rules; label experimental paths separately from stable behavior.

<!-- END:en -->

<!-- LANG:uk -->
## Розширений інженерний довідник

Цей додаток є довідником супроводу для **{{PROJECT}}**. Він розширює специфічний контракт проєкту вище, але не стверджує, що запланована функція вже існує. Можливість вважається актуальною лише тоді, коли реалізація, тести й документація узгоджені. Кожне твердження має вести до коду, конфігурації, відтворюваної команди або зафіксованого результату.

### Як читати статус

Використовуйте точні формулювання. **Реалізовано** означає, що код є в основній гілці; **перевірено** — що названа перевірка пройшла на вказаній ревізії та середовищі; **експериментально** — що поведінка або сумісність усе ще обмежені; **заплановано** — що реалізація не заявляється. Успішний host-тест не доводить працездатність freestanding-цілі, графічної сесії чи production-розгортання. Завжди зазначайте конкретний перевірений контур.

### Архітектура та власність

Для кожної відповідальності визначайте одного основного власника. Розділяйте політику, оркестрацію, доменні правила, нативне виконання, адаптери й подання там, де відрізняються рівні довіри або життєвий цикл. Публічна межа повинна мати версію, контракт входу, контракт виходу, модель помилок і правило сумісності. Міжмодульний виклик не повинен непомітно обходити задокументованого власника. Зміна межі має одночасно оновлювати контракт споживача та його перевірку.

### Вхідні дані, дані та стани

Вважайте файли, мережеві відповіді, введення користувача, маніфести й результати зовнішніх інструментів недовіреними до розбору та перевірки. До побічних ефектів перевіряйте тип, кодування, розмір, глибину, числовий діапазон і семантику шляхів. Для форматів збереження задавайте явні версії. Переходи станів мають бути названі й придатні до перевірки; опишіть перезапуск, переривання, дубльовані запити, частковий запис і конкурентний доступ. Віддавайте перевагу атомарним оновленням і обмеженому відновленню замість тихого ремонту.

### Поведінка помилок

Помилки є частиною контракту продукту. Для збоїв, які мають розпізнавати користувачі або автоматизація, визначайте стабільні діагностики. Зберігайте первинну причину, визначайте ресурс і підказуйте безпечну наступну дію. Не перетворюйте невідому помилку на успіх, не приховуйте невдале очищення та не повторюйте неідемпотентну операцію без ідентифікатора запиту або еквівалентного захисту. Після підтвердження скасування завдання не повинно створювати нових побічних ефектів.

### Безпека та приватність

Застосовуйте мінімальні привілеї. Розділяйте інспекцію й зміну, попередній перегляд і виконання, перевірений план і дозвіл на дію. Руйнувальні або віддалені операції потребують явного шляху авторизації. Обмежуйте архіви, парсери, розпакування, рекурсію, обсяг виводу, час і пам’ять. Ніколи не додавайте до репозиторію токени, приватні ключі, персональні дані або незамасковані локальні шляхи. Логи мають бути корисними, але не копіювати секрети чи приватні дані в довготривалі записи. Документуйте, що залишається локальним і що перетинає межу процесу або мережі.

### Відтворюваність і докази

Відтворюваний результат називає ревізію джерела, конфігурацію збірки, toolchain, платформу, важливі вхідні дані, параметри та команду. Для випадкових або симуляційних процесів фіксуйте seed і модель часу. Для бенчмарків зазначайте хост і не робіть універсальних рейтингів за одним запуском. Для релізних артефактів зберігайте контрольні суми, маніфести й походження. Скриншот є доказом лише тоді, коли його знято з конкретної запущеної збірки та можна пов’язати з ревізією й середовищем; схему або концепт-рендер потрібно так і позначати.

### Продуктивність і ресурси

Встановлюйте явні бюджети пам’яті, CPU, I/O, затримки, часу запуску й обсягу збережених даних. Кожен необмежений цикл, черга, кеш, архів і рекурсивний обхід потребує ліміту або обґрунтованої потокової стратегії. Спершу вимірюйте, потім оптимізуйте; зберігайте стабільне навантаження й порівнюйте еквівалентні збірки. Зазначайте прогрів, розкид і середовище вимірювання. Швидкий мікробенчмарк не доводить чутливість застосунку, а успішна збірка не доводить швидкодію під час виконання.

### Сумісність та інтеграції

Перелічуйте підтримувані ОС, архітектури, компілятори, runtime й зовнішні інструменти. Розділяйте обов’язкові залежності та необов’язкові інтеграції. Версіонуйте контракти й визначайте міграцію до зміни форматів збереження або публічних інтерфейсів. Адаптер сумісності має чітко відхиляти непідтримувані входи, а не мовчки переосмислювати їх. Якщо провайдер необов’язковий, основний шлях має залишатися зрозумілим і тестованим без нього.

### Стратегія перевірки

Використовуйте найвужчий тест, який доводить твердження, а потім додавайте ширші докази відповідно до ризику інтеграції. Unit-тести перевіряють локальні правила; contract-тести — межі; integration-тести — реальні адаптери; acceptance-тести — видимі користувачеві результати; regression-тести зберігають виправлену поведінку. Статичний аналіз, fuzzing, санітайзери й runtime-тести відповідають на різні питання. Називайте кожну команду та її охоплення. Не називайте частковий набір повним набором тестів проєкту.

### Інтерфейс і доступність

Завершений інтерфейс охоплює більше, ніж екран за замовчуванням. Визначайте стани завантаження, порожнього вмісту, помилки, вимкнення, успіху, переривання й відмови в дозволі. Зберігайте керування клавіатурою, видимий фокус, читабельний контраст, зрозумілі підписи, масштабування та локалізацію. Декор не замінює ієрархію. Скриншот має показувати реальний стан із достатнім контекстом; він не повинен приховувати помилки, перебільшувати можливості або містити вигадану телеметрію.

### Реліз і зміни

Кандидат на реліз потребує версії, опису змін, рецепта збірки, тестів, переліку артефактів, контрольних сум і відомих обмежень. Підписування відокремлюйте від збірки; секрети підпису мають залишатися лише в середовищі релізу. Фіксуйте, чи було пропущено необов’язкові облікові дані або інтеграції. Для міграції описуйте старий і новий формати, шлях відкату й вікно сумісності. Не називайте артефакт стабільним лише тому, що його завантажено.

### Перевірка змін і внески

Робіть зміни достатньо малими для перевірки, але достатньо повними для доказу. Pull request має пояснювати проблему користувача або супроводу, обрану межу, вплив на сумісність, ризик, тести й докази. Оновлюйте документацію разом зі змінами поведінки. Згенеровані файли мають бути відтворюваними, а їхнє походження — поясненим. Прибирайте застарілі приклади лише після міграції посилань і споживачів. Рев’юер повинен простежити кожне важливе твердження до зміненого файлу або виконаної перевірки.

### Документація та супровід

Ставтеся до документації як до інтерфейсу. Використовуйте стабільні заголовки, робочі відносні посилання, явні передумови й команди з указаним початковим каталогом. Позначайте кроки, специфічні для платформи. Відокремлюйте поточну поведінку від пропозицій та історичних нотаток. Якщо команда завершується помилкою, назвіть імовірну причину й наступний діагностичний крок замість обіцянки універсального виправлення. README має орієнтувати; вичерпні деталі належать до поглиблених посібників.

### Політика візуальних доказів

Брендова обкладинка — це айдентика. Архітектурна ілюстрація — це схема. Концепт інтерфейсу — це прототип. Скриншотом є лише кадр застосунку, захоплений із реальної збірки. Розділяйте ці категорії у назвах файлів, alt-текстах і підписах. Для опублікованого кадру зазначайте версію, коміт, ОС, графічний або медіабекенд, тестові дані й дату захоплення. Не публікуйте секрети, приватні дані клієнтів чи вигаданий стан.

### Передача супроводу

Новий супроводжувач повинен знайти канонічну точку входу, запустити найменшу змістовну перевірку, відшукати карту архітектури, зрозуміти межу безпеки, відтворити повідомлену помилку й визначити наступну безпечну зміну. Якщо будь-який крок залежить від приватного знання, додайте пояснення або скрипт, що робить операцію повторюваною. Проєкт не стає придатним до супроводу лише тому, що компілюється на машині одного розробника.

### Принцип роботи

Віддавайте перевагу явним контрактам замість переказів, вимірюванням замість прикметників, доказам замість упевненості й відновлюваній поведінці замість прихованої магії. Репозиторій має бути чесним: реалізоване позначається як реалізоване, невизначене — як невизначене, а відсутні докази фіксуються як відсутні. Цей довідник є стандартом якості для подальшої роботи, а не сертифікатом виконання кожного пункту.

### Каталог контролів


#### 01. Мета й поза межами

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 02. Зрілість можливостей

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 03. Джерело істини

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 04. Власність модулів

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 05. Публічний API

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 06. Внутрішній API

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 07. Модель даних

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 08. Версії схем

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 09. Формат серіалізації

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 10. Розбір входу

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 11. Перевірка входу

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 12. Значення за замовчуванням

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 13. Обмеження ресурсів

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 14. Числові межі

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 15. Шляхи файлової системи

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 16. Модель дозволів

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 17. Автомат станів

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 18. Переходи життєвого циклу

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 19. Паралельність

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 20. Стратегія блокувань

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 21. Скасування

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 22. Політика повторів

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 23. Дедлайни й тайм-аути

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 24. Детермінований порядок

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 25. Керування seed

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 26. Джерела часу

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 27. Випадковість

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 28. Збереження стану

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 29. Атомарний запис

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 30. Відновлення

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 31. Відкат

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 32. Класифікація помилок

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 33. Коди діагностики

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 34. Політика логування

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 35. Межі приватності

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 36. Робота із секретами

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 37. Мінімальні привілеї

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 38. Політика sandbox

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 39. Зовнішні залежності

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 40. Фіксація залежностей

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 41. Пошук toolchain

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 42. Фіксація середовища

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 43. Відтворювані збірки

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 44. Маніфест артефактів

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 45. Контрольні суми

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 46. Підписи

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 47. Походження

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 48. Модульні тести

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 49. Інтеграційні тести

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 50. Приймальні тести

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 51. Регресійні тести

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 52. Fuzz-тестування

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 53. Статичний аналіз

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 54. Динамічний аналіз

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 55. Тестові фікстури

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 56. Golden-файли

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 57. Твердження про покриття

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 58. Бюджети продуктивності

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 59. Час запуску

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 60. Пропускна здатність

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 61. Бюджет пам’яті

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 62. Бюджет CPU

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 63. Бюджет I/O

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 64. Підтримка платформ

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 65. Підтримка архітектур

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 66. Стабільність ABI

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

#### 67. Зворотна сумісність

Визначте власника, прийняті входи, виходи, підтримувані стани та явні не-цілі. Тримайте контракт біля реалізації й додавайте посилання на тест, який його перевіряє.

#### 68. Шлях міграції

Перевіряйте недовірений ввід до побічних ефектів. Обмежуйте розмір, час, шляхи й дозволи; вимагайте явної авторизації для руйнівних або віддалених дій; відмовляйте за відсутності повноважень.

#### 69. Політика вилучення

Назвіть спостережуваний критерій прийняття й зробіть тест детермінованим. Фіксуйте команду, середовище та результат; успішний unit-тест не сертифікує інший контур інтеграції чи релізу.

#### 70. Локалізація

Опишіть переходи станів, ідемпотентність, паралельність, скасування та відновлення. Не вважайте запит завершенням операції; звіряйте фінальний стан з авторитетним джерелом.

#### 71. Доступність

Встановіть вимірюваний бюджет і назвіть середовище вимірювання. Уникайте необмежених черг, кешів і рекурсії; фіксуйте розкид та порівнюйте лише еквівалентні збірки й навантаження.

#### 72. Навігація клавіатурою

Перелічіть підтримувані платформи, toolchain та версії. Визначте правила сумісності, міграції й вилучення; експериментальні шляхи позначайте окремо від стабільної поведінки.

<!-- END:uk -->

<!-- LANG:ru -->
## Расширенный инженерный справочник

Это приложение — справочник сопровождения для **{{PROJECT}}**. Оно расширяет специфический контракт проекта выше, но не утверждает, что запланированная функция уже существует. Возможность считается актуальной только тогда, когда реализация, тесты и документация согласованы. Каждое утверждение должно вести к коду, конфигурации, воспроизводимой команде или зафиксированному результату.

### Как читать статус

Используйте точные формулировки. **Реализовано** означает, что код есть в основной ветке; **проверено** — что названная проверка прошла на указанной ревизии и окружении; **экспериментально** — что поведение или совместимость ещё ограничены; **запланировано** — что реализация не заявляется. Успешный host-тест не доказывает работоспособность freestanding-цели, графической сессии или production-развёртывания. Всегда называйте конкретный проверенный контур.

### Архитектура и владение

Для каждой ответственности определяйте одного основного владельца. Разделяйте политику, оркестрацию, доменные правила, нативное выполнение, адаптеры и представление там, где различаются уровни доверия или жизненный цикл. Публичная граница должна иметь версию, контракт входа, контракт выхода, модель ошибок и правило совместимости. Межмодульный вызов не должен незаметно обходить документированного владельца. Изменение границы должно одновременно обновлять контракт потребителя и его проверку.

### Входные данные, данные и состояния

Считайте файлы, сетевые ответы, ввод пользователя, манифесты и вывод внешних инструментов недоверенными до разбора и проверки. До побочных эффектов проверяйте тип, кодировку, размер, глубину, числовой диапазон и семантику путей. Для форматов хранения задавайте явные версии. Переходы состояний должны быть названы и доступны для проверки; опишите перезапуск, прерывание, дублирующиеся запросы, частичную запись и конкурентный доступ. Предпочитайте атомарные обновления и ограниченное восстановление скрытому «ремонту».

### Поведение ошибок

Ошибки — часть контракта продукта. Для сбоев, которые должны распознавать пользователи или автоматизация, задавайте стабильные диагностики. Сохраняйте первопричину, определяйте затронутый ресурс и подсказывайте безопасное следующее действие. Не превращайте неизвестную ошибку в успех, не скрывайте неудачную очистку и не повторяйте неидемпотентную операцию без идентификатора запроса или эквивалентной защиты. После подтверждения отмены задача не должна создавать новые побочные эффекты.

### Безопасность и приватность

Используйте минимальные привилегии. Разделяйте инспекцию и изменение, предварительный просмотр и выполнение, проверенный план и разрешение на действие. Разрушающие или удалённые операции требуют явного пути авторизации. Ограничивайте архивы, парсеры, распаковку, рекурсию, объём вывода, время и память. Никогда не добавляйте в репозиторий токены, приватные ключи, персональные данные или незамаскированные локальные пути. Логи должны быть полезны, но не копировать секреты или приватные данные в долговременные записи. Документируйте, что остаётся локальным и что пересекает границу процесса или сети.

### Воспроизводимость и доказательства

Воспроизводимый результат называет ревизию исходников, конфигурацию сборки, toolchain, платформу, важные входные данные, параметры и команду. Для случайных или симуляционных процессов фиксируйте seed и модель времени. Для бенчмарков указывайте хост и не делайте универсальных рейтингов по одному запуску. Для релизных артефактов храните контрольные суммы, манифесты и происхождение. Скриншот является доказательством только тогда, когда он снят с конкретной запущенной сборки и связан с её ревизией и окружением; схему или концепт-рендер нужно так и обозначать.

### Производительность и ресурсы

Устанавливайте явные бюджеты памяти, CPU, I/O, задержки, времени запуска и объёма хранимых данных. Каждый неограниченный цикл, очередь, кэш, архив и рекурсивный обход требует лимита или обоснованной потоковой стратегии. Сначала измеряйте, затем оптимизируйте; сохраняйте стабильную нагрузку и сравнивайте эквивалентные сборки. Указывайте прогрев, разброс и среду измерения. Быстрый микробенчмарк не доказывает отзывчивость приложения, а успешная сборка не доказывает быстродействие во время выполнения.

### Совместимость и интеграции

Перечисляйте поддерживаемые ОС, архитектуры, компиляторы, runtime и внешние инструменты. Разделяйте обязательные зависимости и необязательные интеграции. Версионируйте контракты и определяйте миграцию до изменения форматов хранения или публичных интерфейсов. Адаптер совместимости должен ясно отклонять неподдерживаемые входы, а не молча переосмысливать их. Если провайдер необязателен, основной путь должен оставаться понятным и тестируемым без него.

### Стратегия проверки

Используйте самый узкий тест, который доказывает утверждение, а затем добавляйте более широкие доказательства по мере интеграционного риска. Unit-тесты проверяют локальные правила; contract-тесты — границы; integration-тесты — реальные адаптеры; acceptance-тесты — видимые пользователю результаты; regression-тесты сохраняют исправленное поведение. Статический анализ, fuzzing, санитайзеры и runtime-тесты отвечают на разные вопросы. Называйте каждую команду и её охват. Не называйте частичный набор полным набором тестов проекта.

### Интерфейс и доступность

Готовый интерфейс охватывает больше, чем экран по умолчанию. Определяйте состояния загрузки, пустого содержимого, ошибки, отключения, успеха, прерывания и отказа в разрешении. Сохраняйте управление клавиатурой, видимый фокус, читаемый контраст, понятные подписи, масштабирование и локализацию. Декор не заменяет иерархию. Скриншот должен показывать реальное состояние с достаточным контекстом; он не должен скрывать ошибки, преувеличивать возможности или содержать выдуманную телеметрию.

### Релиз и изменения

Кандидат на релиз требует версии, описания изменений, рецепта сборки, тестов, перечня артефактов, контрольных сумм и известных ограничений. Подписание отделяйте от сборки; секреты подписи должны оставаться только в релизном окружении. Фиксируйте, были ли пропущены необязательные учётные данные или интеграции. Для миграции опишите старый и новый форматы, путь отката и окно совместимости. Не называйте артефакт стабильным только потому, что он загружен.

### Ревью и вклад

Делайте изменения достаточно небольшими для проверки, но достаточно полными для доказательства. Pull request должен объяснять проблему пользователя или сопровождения, выбранную границу, влияние на совместимость, риск, тесты и доказательства. Обновляйте документацию вместе с изменением поведения. Сгенерированные файлы должны быть воспроизводимыми, а их происхождение — объяснено. Удаляйте устаревшие примеры только после миграции ссылок и потребителей. Ревьюер должен проследить каждое важное утверждение до изменённого файла или выполненной проверки.

### Документация и сопровождение

Относитесь к документации как к интерфейсу. Используйте стабильные заголовки, рабочие относительные ссылки, явные предпосылки и команды с указанным стартовым каталогом. Отмечайте шаги, зависящие от платформы. Разделяйте текущее поведение, предложения и исторические заметки. Если команда завершается ошибкой, назовите вероятную причину и следующий диагностический шаг, а не обещайте универсальное исправление. README должен помогать сориентироваться; исчерпывающие детали размещайте в профильных руководствах.

### Политика визуальных доказательств

Брендовая обложка — элемент айдентики. Архитектурная иллюстрация — схема. Концепт интерфейса — прототип. Скриншотом является только кадр приложения, захваченный из реальной сборки. Разделяйте эти категории в именах файлов, alt-текстах и подписях. Для опубликованного кадра указывайте версию, коммит, ОС, графический или медиа-бэкенд, тестовые данные и дату захвата. Не публикуйте секреты, приватные данные клиентов или выдуманное состояние.

### Передача сопровождения

Новый сопровождающий должен найти каноническую точку входа, запустить минимальную содержательную проверку, найти карту архитектуры, понять границу безопасности, воспроизвести сообщённый сбой и определить следующее безопасное изменение. Если любой шаг зависит от приватного знания, добавьте объяснение или скрипт, делающий операцию повторяемой. Проект не становится сопровождаемым лишь потому, что компилируется на машине одного разработчика.

### Принцип работы

Предпочитайте явные контракты пересказам, измерения прилагательным, доказательства уверенности и восстанавливаемое поведение скрытой магии. Репозиторий должен быть честным: реализованное обозначается как реализованное, неопределённое — как неопределённое, а отсутствие доказательств фиксируется как отсутствие доказательств. Этот справочник — стандарт качества для дальнейшей работы, а не сертификат выполнения каждого пункта.

### Каталог контролей


#### 01. Цель и не-цели

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 02. Зрелость возможностей

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 03. Источник истины

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 04. Владение модулями

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 05. Публичный API

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 06. Внутренний API

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 07. Модель данных

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 08. Версионирование схем

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 09. Формат сериализации

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 10. Разбор входных данных

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 11. Проверка входных данных

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 12. Значения по умолчанию

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 13. Лимиты ресурсов

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 14. Числовые границы

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 15. Пути файловой системы

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 16. Модель разрешений

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 17. Машина состояний

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 18. Переходы жизненного цикла

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 19. Параллелизм

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 20. Стратегия блокировок

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 21. Отмена

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 22. Политика повторов

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 23. Дедлайны и тайм-ауты

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 24. Детерминированный порядок

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 25. Управление seed

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 26. Источники времени

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 27. Случайность

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 28. Хранение состояния

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 29. Атомарная запись

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 30. Восстановление

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 31. Откат

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 32. Классификация ошибок

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 33. Коды диагностики

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 34. Политика логирования

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 35. Границы приватности

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 36. Работа с секретами

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 37. Минимальные привилегии

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 38. Политика sandbox

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 39. Внешние зависимости

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 40. Фиксация зависимостей

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 41. Обнаружение toolchain

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 42. Фиксация окружения

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 43. Воспроизводимые сборки

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 44. Манифест артефактов

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 45. Контрольные суммы

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 46. Подписи

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 47. Происхождение

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 48. Модульные тесты

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 49. Интеграционные тесты

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 50. Приёмочные тесты

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 51. Регрессионные тесты

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 52. Fuzz-тестирование

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 53. Статический анализ

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 54. Динамический анализ

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 55. Тестовые фикстуры

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 56. Golden-файлы

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 57. Заявления о покрытии

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 58. Бюджеты производительности

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 59. Время запуска

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 60. Пропускная способность

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 61. Бюджет памяти

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 62. Бюджет CPU

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 63. Бюджет I/O

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 64. Поддержка платформ

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 65. Поддержка архитектур

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 66. Стабильность ABI

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

#### 67. Обратная совместимость

Определите владельца, принимаемые входы, выходы, поддерживаемые состояния и явные не-цели. Держите контракт рядом с реализацией и добавляйте ссылку на тест, который его проверяет.

#### 68. Путь миграции

Проверяйте недоверенный ввод до побочных эффектов. Ограничивайте размер, время, пути и разрешения; требуйте явной авторизации для разрушающих или удалённых действий; отказывайте при отсутствии полномочий.

#### 69. Политика удаления

Назовите наблюдаемый критерий приёмки и сделайте тест детерминированным. Фиксируйте команду, окружение и результат; успешный unit-тест не сертифицирует другой контур интеграции или релиза.

#### 70. Локализация

Опишите переходы состояний, идемпотентность, параллелизм, отмену и восстановление. Не считайте принятие запроса завершением операции; сверяйте итоговое состояние с авторитетным источником.

#### 71. Доступность

Установите измеримый бюджет и назовите среду измерения. Избегайте неограниченных очередей, кэшей и рекурсии; фиксируйте разброс и сравнивайте только эквивалентные сборки и нагрузки.

#### 72. Навигация с клавиатуры

Перечислите поддерживаемые платформы, toolchain и версии. Определите правила совместимости, миграции и удаления; экспериментальные пути отмечайте отдельно от стабильного поведения.

<!-- END:ru -->

<!-- LANG:zh -->
## 扩展工程指南

本附录是 **{{PROJECT}}** 的维护参考，用于补充上文的项目专属契约；它并不意味着计划中的功能已经实现。只有当实现、测试和文档彼此一致时，某项能力才可以被描述为当前能力。每一项重要陈述都应能够追溯到代码、配置、可复现命令或已记录的结果。不要把愿景写成现状，也不要用宣传性措辞替代实现证据。

### 如何理解状态

请使用准确的状态词。**已实现**表示代码已存在于默认分支；**已验证**表示指定检查在明确的提交和环境中通过；**实验性**表示行为或兼容性仍有边界；**计划中**表示尚不作实现声明。主机测试通过并不能证明 freestanding 目标、图形桌面会话或生产部署可用。每项结论都要说明实际检查的构建目标、平台、命令和范围。

### 架构与责任归属

每项职责都必须有一个明确的主要所有者。策略、流程编排、领域规则、原生执行、适配器和界面呈现应按照信任边界与生命周期进行划分。公共边界需要版本、输入契约、输出契约、错误模型和兼容性规则。跨模块调用不能悄悄绕过文档中指定的所有者。改变边界时，应同时更新调用方契约、实现、测试和迁移说明，不能只修改其中一层。

### 输入、数据与状态

文件、网络响应、用户输入、清单以及外部工具输出，在完成解析和验证之前都应视为不可信。执行副作用前，应检查类型、编码、长度、嵌套深度、数值范围和路径语义。持久化格式必须有明确版本。状态转换需要命名并可审查；应说明重启、中断、重复请求、部分写入和并发访问时的行为。优先采用原子更新和有界恢复，不要执行静默修复或在错误状态下继续写入。

### 错误行为

错误是产品契约的一部分。对用户或自动化需要识别的失败，应提供稳定诊断代码。保留原始原因，指出受影响的资源，并给出安全的下一步操作。不能把未知错误转换为成功，不能隐藏清理失败，也不能在缺少请求标识或幂等保护时重试非幂等操作。任务一旦确认取消，就不应继续产生新的副作用。错误信息应可操作，但不能泄露密钥、个人数据或内部环境细节。

### 安全与隐私

遵守最小权限原则。区分只读检查与写入修改、预览与执行、已验证计划与实际授权。破坏性或远程操作必须有明确的授权路径。对归档文件、解析器、解压、递归、输出量、运行时间和内存使用设置上限。不要把令牌、私钥、个人信息或未经脱敏的本地路径提交到仓库。日志需要有用，但不能把秘密或私密负载复制到长期记录中。清楚说明哪些数据留在本机，哪些数据会跨进程或网络边界。

### 可复现性与证据

可复现结果应注明源代码提交、构建配置、工具链、平台、关键输入、参数和执行命令。对随机流程或模拟流程，记录随机种子和时钟模型。基准测试要注明主机环境，不能根据一次运行发布通用排名。发布制品要保留校验和、清单和来源信息。只有从明确的运行构建中实际采集、并能关联到提交和环境的界面画面，才是真实截图；架构图或概念渲染必须明确标注，不能冒充运行证据。

### 性能与资源纪律

为内存、CPU、I/O、延迟、启动时间和保留数据量设定明确预算。每个无界循环、队列、缓存、归档处理和递归遍历都需要上限或经过论证的流式方案。先测量，再优化；固定工作负载，并比较相同条件下的构建版本。记录预热阶段、结果波动和测量环境。微基准很快并不代表应用响应良好，编译成功也不代表运行时性能符合要求。

### 兼容性与集成

列出支持的操作系统、体系结构、编译器、运行时和外部工具。区分必需依赖与可选集成。修改持久化格式或公共接口前，应先定义版本和迁移行为。兼容性适配器必须清晰拒绝不支持的输入，而不是静默重新解释。如果某个提供程序是可选的，核心路径也应当在没有该提供程序时保持清晰并可测试。

### 验证策略

先使用能够证明某项声明的最小范围测试，再根据集成风险增加更广泛的证据。单元测试验证局部规则；契约测试验证边界；集成测试验证真实适配器；验收测试验证用户可见结果；回归测试保护已修复行为。静态分析、模糊测试、消毒器和运行测试回答的是不同问题。每条检查命令都必须说明目标和覆盖范围。不能把部分测试集合称为完整项目测试。

### 界面质量与无障碍

完整界面不仅是默认屏幕。必须定义加载、空内容、错误、禁用、成功、中断和权限拒绝等状态。保留键盘操作、可见焦点、清晰对比度、语义标签、缩放布局和本地化能力。装饰不能替代信息层级。截图应展示真实状态，并提供足够上下文以理解任务；不得隐藏错误、夸大能力或使用伪造的遥测数据。

### 发布与变更纪律

发布候选版本必须包含版本号、变更摘要、构建方法、测试结果、制品清单、校验和及已知限制。代码签名与构建流程分离，签名秘密只保留在受控发布环境中。记录可选凭据或集成是否被跳过。迁移必须说明旧格式、新格式、回滚方式和兼容窗口。制品仅仅上传成功，并不意味着它已经稳定。

### 评审与贡献

变更应足够小，便于审查，也要足够完整，能够证明结果。Pull request 应说明用户或维护者遇到的问题、选择的架构边界、兼容性影响、风险、测试和证据。行为改变时同步更新文档。生成文件必须可以复现，并说明来源。迁移引用和使用者之前，不要删除旧示例。评审者应能把每项重要声明追溯到具体变更或已执行检查。

### 文档与维护

将文档视为产品接口。使用稳定标题、有效相对链接、明确前置条件，以及标明起始目录的命令。标出平台专属步骤。区分当前行为、提案和历史说明。命令失败时，应说明可能原因和下一步诊断方法，而不是承诺万能修复。README 负责快速定位和理解项目；详尽操作内容应进入专门指南。

### 视觉证据政策

品牌封面属于视觉识别素材。架构插图属于示意图。界面概念属于原型。只有从真实构建版本中采集的应用画面才是产品截图。文件名、替代文本和说明文字必须区分这些类别。发布截图时，应记录应用版本、提交、操作系统、图形或媒体后端、测试数据和采集日期。不要发布秘密、客户私有数据或人为编造的状态。

### 维护交接

新的维护者应能找到规范入口，运行最小而有意义的检查，定位架构图，理解安全边界，复现已报告故障，并判断下一项安全变更。如果任何步骤依赖个人经验，应补充说明或提供可重复执行的脚本。项目仅仅能在某一位开发者的电脑上编译，并不代表它已经具备良好的可维护性。

### 工作原则

优先选择明确契约，而不是口口相传；选择测量数据，而不是形容词；选择可追溯证据，而不是主观信心；选择可恢复行为，而不是隐藏魔法。仓库必须保持诚实：已实现的内容标记为已实现，不确定的内容标记为不确定，缺失证据也必须如实记录。本指南是持续改进的质量标准，并不代表所有条目已经全部达标。

### 控制目录


#### 01. 使命与非目标

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 02. 能力成熟度

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 03. 事实来源

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 04. 模块归属

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 05. 公开 API

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 06. 内部 API

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 07. 数据模型

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 08. 模式版本

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 09. 序列化格式

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 10. 输入解析

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 11. 输入验证

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 12. 默认值

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 13. 资源上限

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 14. 数值边界

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 15. 文件系统路径

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 16. 权限模型

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 17. 状态机

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 18. 生命周期转换

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 19. 并发

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 20. 锁策略

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 21. 取消机制

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 22. 重试策略

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 23. 截止时间与超时

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 24. 确定性排序

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 25. 种子管理

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 26. 时钟来源

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 27. 随机性

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 28. 持久化

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 29. 原子写入

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 30. 故障恢复

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 31. 回滚

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 32. 错误分类

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 33. 诊断代码

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 34. 日志策略

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 35. 隐私边界

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 36. 秘密信息处理

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 37. 最小权限

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 38. 沙箱策略

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 39. 外部依赖

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 40. 依赖锁定

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 41. 工具链发现

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 42. 环境记录

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 43. 可复现构建

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 44. 制品清单

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 45. 校验和

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 46. 数字签名

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 47. 来源追踪

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 48. 单元测试

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 49. 集成测试

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 50. 验收测试

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 51. 回归测试

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 52. 模糊测试

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 53. 静态分析

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 54. 动态分析

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 55. 测试夹具

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 56. 基准文件

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 57. 覆盖率声明

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 58. 性能预算

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 59. 启动延迟

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 60. 吞吐量

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 61. 内存预算

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 62. CPU 预算

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 63. I/O 预算

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 64. 平台支持

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 65. 架构支持

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 66. ABI 稳定性

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。

#### 67. 向后兼容

为此项控制指定唯一责任方，明确接受的输入、产生的输出、支持的状态和不包含的范围。契约应与实现放在一起，并附上能够验证它的测试或检查命令。不能只写愿景；必须说明当前代码实际承诺了什么，以及哪些情况仍然不支持。

#### 68. 迁移路径

在产生任何副作用之前验证所有不可信输入。为大小、时长、路径、权限和递归深度设置边界；破坏性操作或远程操作必须经过明确授权。缺少权限、身份或可信证据时，应拒绝执行并给出可理解的诊断。

#### 69. 弃用策略

定义可以观察和重复验证的验收信号，并保持测试具有确定性。记录准确命令、运行环境、输入参数和结果。单元测试通过不等于集成、图形会话、安装包或发布流程已经通过；不同验证通道必须分别报告。

#### 70. 本地化

明确状态转换、幂等规则、并发访问、取消语义和恢复行为。请求被接受不代表操作完成；必须向权威状态源核对最终结果。处理部分写入、重复请求和进程中断时，不得把不完整状态伪装成成功。

#### 71. 无障碍

为该控制设定可测量的资源预算，并记录测量环境。限制无界队列、缓存、递归和持久化数据；报告预热、波动和失败情况，只比较相同条件下的构建与工作负载。一次快速运行不能替代稳定的性能证据。

#### 72. 键盘导航

列出支持的平台、架构、工具链和版本。为公共接口、ABI、数据格式和依赖定义兼容、迁移与弃用规则。实验性路径必须单独标识，不能与稳定能力混为一谈；不支持的输入应明确拒绝，不得静默转换。


### 运行场景与维护操作

#### 从干净环境开始
从干净环境开始验证时，应记录操作系统、体系结构、工具链版本、依赖来源、工作目录和环境变量。清理旧构建产物后，再执行 README 中的最小构建路径。若流程依赖本机缓存、全局安装或未记录的环境变量，就不能声称它可以在干净环境中复现。将缺失的前置条件写入文档或自动化脚本。

#### 配置变更
配置项应有名称、类型、默认值、允许范围、兼容性说明和失败行为。无效配置应在启动或执行副作用前被拒绝。不要在配置损坏时悄悄采用危险默认值；需要回退时，必须明确记录回退原因，并让用户能够辨认实际生效的值。配置迁移应可重复且有测试。

#### 外部依赖
外部工具的版本、调用方式和退出码都可能改变。将依赖分为必需、可选和仅用于开发的类别。启动时发现缺少必需依赖，应给出准确名称和安装方向；可选依赖缺失时，应说明哪些功能不可用，而不是让核心流程以难以诊断的方式崩溃。对工具输出应做结构化解析和边界检查。

#### 长时间任务
长时间任务应有进度、取消、超时和最终状态。进度必须反映可观测阶段，而非虚构百分比。取消被确认后，不应再启动新任务或写入结果。任务超时后应执行有界清理，并记录哪些副作用已经发生。若无法安全回滚，应明确提示当前状态及人工恢复步骤。

#### 文件与目录操作
对路径执行写入前，应解析路径并确认目标位于允许的工作区。防止符号链接、路径穿越、重复文件名和竞态条件绕过目录边界。临时文件应放在受控位置，使用安全权限，并在完成或失败后清理。原子替换应先写入完整临时文件，再执行替换；不得直接覆盖唯一副本。

#### 网络边界
每个网络调用都应有明确目标、超时、大小限制、错误处理和重试策略。对重试行为，应区分幂等请求与非幂等请求。TLS 验证不能被静默关闭；凭据应使用宿主提供的安全存储。网络不可用时，离线模式和失败模式必须清晰区分。不得把连接成功解释为远端业务操作已完成。

#### 并发与资源
共享状态需要明确同步策略。线程、任务、工作队列和缓存必须有上限，并能在关闭时收敛。锁顺序应稳定，避免等待时持有不必要的资源。资源耗尽时应返回可识别错误，不得无限增长内存或在磁盘上持续堆积临时数据。压力测试应覆盖慢速设备和异常输入。

#### 诊断记录
诊断记录应提供时间、阶段、关联 ID、稳定错误码和必要上下文。避免仅输出“failed”或完整转储敏感数据。多阶段任务应使用同一个关联标识，使调用方能够把计划、执行和验证结果串联起来。日志轮转、存储容量和保留时间也应有明确边界。

#### 升级与迁移
升级说明必须列出兼容范围、数据迁移、配置变更和回滚条件。迁移前应验证输入数据，迁移中应保持可恢复性，迁移后应验证关键不变量。不要假设用户会从上一个版本直接升级；实际迁移路径可能跨越多个版本。删除旧格式前，先确认备份、恢复和导出流程可用。

#### 版本与发布
版本号应与变更范围一致。发布说明要区分新增功能、行为变化、修复、安全修正、已知限制和不兼容变更。构建产物必须能关联到源提交和构建流程。对于跳过的签名、集成测试或平台验证，必须明确写出；不能用一个总的“release passed”掩盖缺失的检查。

#### 支持请求
可复现的问题报告应包含版本、提交、平台、最小输入、执行命令、实际结果、预期结果和脱敏后的日志。不要要求用户公开令牌、私钥、个人文件或完整环境转储。收到报告后，先确认问题是否可重现，再缩小输入范围，最后添加回归测试。修复应验证原始故障路径，而不只是让示例运行成功。

#### 视觉素材审核
发布前检查所有图片的来源、用途、替代文本和更新时间。品牌封面不应冒充屏幕截图；架构图不能冒充实时遥测；界面原型不能被描述为已发布功能。真实截图应来自当前构建，画面必须清晰、无秘密信息，并记录采集环境。若截图无法验证，应删除或明确标注为概念图。

### 故障处置目录

- **构建找不到工具链：**先检查记录的版本与 PATH，再检查可选工具是否被误设为必需依赖；不要通过全局安装的偶然状态掩盖缺失的项目配置。
- **配置解析失败：**定位具体键、类型和文件版本；在产生副作用前返回稳定错误码，并提供可恢复的配置样例。
- **测试在不同机器上不一致：**固定种子、时钟、区域设置、依赖版本和输入顺序；先比较环境差异，再判断是否为代码回归。
- **程序退出但状态不明：**查询权威状态源和操作回执；若无法确认结果，应标记为未知并避免盲目重复非幂等操作。
- **输出文件不完整：**检查临时文件、原子替换、磁盘空间和进程终止路径；保留原始输入并创建最小复现用例。
- **任务取消后仍有写入：**检查取消传播、队列消费和异步回调；取消确认必须成为副作用停止的边界。
- **内存持续增长：**记录工作集和对象数量，检查缓存上限、队列容量、订阅释放和异常路径清理。
- **性能结果波动：**记录 CPU 频率、电源模式、后台负载、温度、预热和测量次数；不要只保留最好的一次结果。
- **权限错误：**确认目标资源、账户身份、最小权限和安全策略；不要用管理员权限绕过未解释的访问边界。
- **兼容性回归：**比较公共契约、ABI、配置格式和依赖版本；添加覆盖旧行为的回归测试再发布修复。
- **截图与描述不符：**核对构建提交、运行模式和界面状态；若来源无法验证，就将图片降级为概念示意或直接移除。
- **发布制品无法追溯：**检查清单、校验和、源提交和构建日志；无法建立来源链的文件不能作为正式发布制品。

### 常见维护问题

**为什么一个检查通过仍不能称为全部验证完成？** 因为不同检查覆盖不同边界。单元测试无法证明真实设备、网络服务、图形界面或发布包的行为。应列出通过的检查及未覆盖的边界。

**何时可以把实验性功能标为稳定？** 需要稳定契约、兼容性说明、可靠错误行为、覆盖关键路径的测试和可复现的发布证据。代码存在或演示成功都不足以单独证明稳定。

**如何记录暂时不能完成的验证？** 写明阻塞条件、受影响的平台或功能、已经执行的命令、可见结果以及解除阻塞所需的证据。不要把未执行的检查计为通过。

**为什么要保存失败结果？** 失败输出可帮助定位环境差异、边界错误和回归。应保留必要上下文并脱敏，避免只保存最终成功结果。

**概念图可以放在 README 中吗？** 可以，但必须明确标为概念图、示意图或设计原型，不能使用“当前截图”“实际界面”等措辞。

**如何确认一个截图是当前的？** 关联截图与当前提交、构建版本、平台和采集日期，并确认图片内容确实来自正在运行的应用，而非静态 SVG 或后期合成。

**何时需要更新 README？** 当入口命令、支持平台、主要能力、架构边界、依赖、构建步骤、验证范围或安全约束发生变化时，应同步更新 README 和相关深度文档。

**如何避免文档过时？** 将命令纳入自动检查，将稳定链接作为评审内容，并在变更对应代码时更新文档；定期检查相对链接和示例输入。

**怎样处理可选集成？** 明确安装条件、缺失时的行为和独立验证方式。可选集成失败不应破坏核心工作流，除非文档明确说明该功能依赖它。

**怎样描述未实现的能力？** 将其列入计划或待验证事项，说明当前边界。不要用未来时的愿景描述代替当前功能列表。


### 深度验证场景

#### 首次安装
首次安装检查应验证下载来源、版本、文件权限、必需依赖和首次启动行为。安装程序不得覆盖未识别的数据目录；对于已有配置，应提供明确的保留、迁移或备份策略。验证结果要记录安装来源和最终目录。

#### 全新用户配置
使用没有历史配置的账户验证默认体验，确认自动创建的目录、默认参数和首次运行提示均安全。不能依赖开发者账户中的缓存、密钥或本机工具设置。默认值应适合安全启动，而不是追求隐藏的最大性能。

#### 升级路径
从每个仍受支持的旧版本升级，检查配置转换、数据保留、日志迁移和回滚。对于不支持的跨版本路径，要明确拒绝或要求中间迁移版本；不得静默跳过必要的数据转换。

#### 降级路径
确认新版本写入的数据能否被旧版本读取。若不能，发布说明必须警告用户并说明备份方式。降级工具不应删除新版本独有的数据，除非用户明确选择不可逆清理。

#### 断电与强制终止
在写入中断、进程被终止和系统重启场景下验证恢复逻辑。启动时应检测残留事务、临时文件或不完整清单，并采取安全恢复或隔离策略。未经验证的文件不能被当作完整结果。

#### 磁盘空间不足
模拟空间耗尽，检查错误传播、临时文件清理和原始数据保护。失败时应留下可诊断信息，不能继续写入部分状态并宣告成功。对于大文件处理，需在执行前估算空间或使用有界流式处理。

#### 极慢设备与高延迟
在慢磁盘、低内存或高延迟环境中检查超时、进度、取消和资源限制。不得依赖瞬时响应作为正确性前提。超时值应可解释，并区分设备慢、网络慢和程序死锁。

#### 并发启动
同时启动多个实例，验证锁、工作目录、端口和临时文件隔离。实例冲突时应给出明确提示，不能覆盖另一实例的数据。若允许多实例运行，应说明共享状态和资源竞争策略。

#### 重复请求
重复提交相同请求，验证幂等性、去重键和最终状态。对于不支持重复操作的动作，应在执行前拒绝第二次请求并解释原因。不能因为调用方重试就重复执行危险或昂贵操作。

#### 部分失败
让流程中的一个步骤失败，检查后续步骤是否停止、哪些已完成结果得以保留、如何重新运行以及如何避免重复副作用。报告应区分成功、失败、跳过和未知，而不是只给一个总体布尔值。

#### 权限撤销
在长任务运行时撤销文件、设备或网络权限，验证系统如何安全停止。不得继续使用缓存的授权假设。错误提示应指出所需权限范围，而非要求用户一律提升为管理员。

#### 外部工具版本变化
在工具版本不匹配时检查启动诊断和兼容性策略。若版本在支持范围之外，应明确阻止或降级到已验证路径；不能仅因为命令名称相同就推断行为兼容。

#### 输出损坏
修改或截断生成的文件，再运行验证流程。完整性检查应使用清单、长度、格式解析或哈希，而不是仅检查文件是否存在。损坏数据应被隔离，不能静默覆盖唯一原件。

#### 日志敏感信息
使用包含假令牌、用户路径和私有字段的测试输入，检查日志、异常和崩溃报告是否泄漏。脱敏应发生在数据进入长期日志之前，不能只在最终展示层隐藏。

#### 资源耗尽
逐步增加输入规模，验证内存、CPU、磁盘、队列和递归限制。达到预算后应产生稳定的限额错误并释放资源。测试报告必须说明上限和观测到的结果。

#### 网络中断
在连接建立前、数据传输中和响应完成后分别断开网络，验证重试与恢复。远端操作是否已执行必须通过权威状态查询确认，不能根据连接错误推测远端没有发生变化。

#### 系统时钟变化
测试系统时钟向前或向后调整时，检查超时、缓存、过期令牌和排序是否正确。对持续时间使用单调时钟，对需要日历语义的时间使用带时区的明确表示。

#### 区域设置变化
更换语言、区域设置和时区，检查数字、日期、路径和排序规则。机器可读格式不应依赖用户界面语言。日志和界面应保持可理解，同时避免改变稳定数据格式。

#### 长时间稳定性
在代表性负载下持续运行，观察内存、句柄、线程、文件和日志增长。记录开始状态、结束状态、采样间隔和异常。单次短运行通过不能证明长期稳定。

#### 恢复后的一致性
在故障恢复后重新运行完整性检查，确认关键不变量、索引、清单和引用关系。恢复动作本身也应有日志和测试。若一致性无法确认，应保留数据并给出人工诊断路径，而不是自动删除未知内容。

#### 用户可理解性
让未参与实现的使用者按照 README 独立完成首次构建、最小运行、测试和故障报告。记录遇到的歧义并修订文档。若需要口头补充关键步骤，说明文档或工具界面仍未达到可交接标准。


### 发布审查与交付责任

#### 发布身份
每次发布都应具有唯一版本、源代码提交、构建工作流和可追溯制品。不能用日期或文件名代替版本身份。发布页面、制品清单和变更记录必须引用同一版本，避免出现二进制与说明不一致的情况。

#### 变更摘要
变更摘要应描述用户可见行为、兼容性影响、安全修正和已知限制。避免只列内部提交标题。对于没有用户可见影响的内部整理，也应说明其维护目的和风险边界。

#### 制品清单
列出每个发布制品的文件名、平台、架构、构建模式、大小、哈希和来源提交。若某个平台没有发布制品，应明确说明，而不是让用户根据命名猜测。下载链接必须指向该版本的真实资源。

#### 校验与签名
校验和用于确认文件内容没有变化；数字签名用于建立受信任的发布者身份。两者含义不同，不能互相替代。签名状态、证书链和时间戳验证结果应单独记录。

#### 发布权限
发布动作应由受控工作流执行，密钥只在必要步骤中短暂使用。普通 CI 不应拥有不必要的发布权限。密钥缺失时，流程应清楚标记未签名，而不是伪造成功状态。

#### 回滚判据
明确哪些失败需要回滚、回滚到哪个版本，以及回滚对数据格式的影响。不可逆迁移必须有备份和恢复方案。回滚本身应经过测试，不能等到生产故障后才第一次尝试。

#### 兼容性声明
每次发布都应声明支持的平台、最低版本、工具链和已知限制。未验证的平台不能因为理论上兼容就列为正式支持。变更公共接口时，给出迁移示例和弃用时间线。

#### 安全公告
安全问题应有明确的受理渠道、影响范围、修复版本和披露流程。公开报告不应泄露利用细节或用户秘密。修复说明应让使用者判断是否受影响，以及升级后如何验证风险已消除。

#### 依赖更新
升级依赖时记录来源、版本、变更范围和安全影响。对关键依赖执行兼容测试；对不再维护的依赖，说明替代方案与迁移计划。不能只根据最新版本号推断更安全或更稳定。

#### 数据保留
定义日志、缓存、临时文件、崩溃报告和用户数据的保留策略。删除行为应可预测，涉及用户数据时应有明确提示。诊断信息不应无限积累，也不能在没有说明的情况下覆盖用户数据。

#### 维护者权限交接
维护者变更应移交构建、发布、签名、问题处理和安全响应流程的必要信息。不要把密钥或个人凭据写进文档。仓库权限和自动化权限应按实际职责分配，并定期检查。

#### 发布后验证
发布之后，检查下载链接、校验和、安装过程、启动行为和最小功能路径。发布工作流成功只证明工作流执行完毕，不自动证明用户环境中的安装和运行正确。将发布后验证结果关联到版本。

#### 用户反馈闭环
用户报告应转换为可复现问题、回归用例或明确的待办事项。关闭问题前应说明修复版本和验证方法。没有复现的报告可以保持未确认状态，不能为了清空列表而宣称已解决。

#### 支持期限
对于不再支持的版本，应说明停止维护日期和升级方向。若必须继续支持旧版，应定义安全修复范围和兼容边界。支持期限要能在发布记录中查到，而不是依赖口头约定。

#### 文档审计
每次发布前检查 README 入口、安装命令、版本链接、支持平台、截图来源、许可证和安全联系信息。失效链接和过时命令会直接影响使用者判断，应作为发布质量问题处理。


### 界面体验与真实画面审核

#### 信息层级
界面应首先呈现用户当前需要判断或完成的任务。标题、主操作、状态、辅助信息和危险动作需要有稳定层级。不要让装饰线、背景纹理或大面积徽章抢走注意力。每个区域都应回答一个明确问题，并让用户知道下一步可以做什么。

#### 视觉系统
色彩用于表达品牌、状态和交互层级，不应只为了装饰而增加颜色。使用明确的语义令牌，保持背景、正文、次级文字、边框、焦点和危险状态的一致性。字体层级、行宽、间距和对齐应服务于阅读节奏，而不是堆叠效果。项目之间可以有不同的气质，但同一项目应保持统一。

#### 交互状态
每个可操作控件都要定义默认、悬停、焦点、按下、禁用、等待、成功和失败状态。长任务必须展示正在执行、可取消和最终结果。空数据、网络断开、权限拒绝和数据损坏都应有清晰说明。不要用静态的“成功”样式掩盖后台实际失败。

#### 可访问性
所有主要操作应能通过键盘完成。焦点顺序必须符合任务顺序，焦点样式应清晰可见。为图标和非文本控件提供语义标签；颜色不能是表达状态的唯一手段。文字缩放后布局仍应可用，交互目标需要足够尺寸。支持本地化的布局变化，不能假设字符串长度固定。

#### 响应式布局
窗口缩放、DPI 变化、不同屏幕比例和窄窗口都应有明确行为。内容优先级应决定哪些区域换行、折叠或滚动，不要简单地缩小所有控件。模态窗口必须保持在可见区域内，弹出层不能遮挡关键操作。截图应使用标明的显示比例和缩放环境。

#### 截图采集
截图必须来自正在运行的应用，不能从 SVG 概念图导出后标注为实际界面。采集时记录提交、构建配置、平台、显示分辨率、DPI、运行模式和测试数据。截图内容应能对应 README 中描述的功能，不能出现未来计划中的按钮或伪造遥测值。对敏感信息进行脱敏并保留原始证据的来源记录。

#### 截图选择
选择能证明核心工作流的画面，而不是只选择漂亮的空白首页。一个可靠的截图组应覆盖典型任务、关键状态和必要的诊断信息。每张图都应有简洁说明，告诉读者画面展示了什么、对应哪个版本以及哪些部分仍属实验性。避免过度裁切导致上下文消失。

#### 更新时机
当界面布局、主要流程、状态名称、视觉系统或运行时行为发生变化时，应判断截图是否过期。旧图不能继续代表新版本。无法验证新画面时，宁可暂时不展示截图，也不要用旧图或概念渲染制造完成感。

#### 图像质量
缩放到 README 实际显示宽度后，文字仍应清晰可读。避免低分辨率、重复、过度锐化、压缩伪影和不必要的透明边缘。插图应服务于解释，不能用复杂图案填充空白。优先展示真实界面、明确结构和可读信息，而不是随机纹理。

#### 视觉审查
评审时检查对比度、字体、间距、对齐、焦点、错误状态、空状态和真实数据边界。审查者应能指出具体问题并关联到组件或页面。视觉通过不能替代功能测试；功能通过也不能替代视觉和可访问性检查。

<!-- END:zh -->
