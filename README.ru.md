# Pytyliki — C11 рабочая станция процессорных систем и диагностики оборудования

Pytyliki — среда на C11 для разработчиков, которым нужно исследовать компьютер, измерять ограниченные нагрузки и сохранять воспроизводимые результаты. Она объединяет нативное ядро и CLI с данными о топологии CPU, ISA, памяти и числовой диагностикой, а также отдельный Windows desktop.

## Система — под увеличением

**Наблюдай → Измеряй → Объясняй.** Pytyliki предназначена для повторяемых локальных измерений, а не для универсальных рейтингов оборудования.

- Определение модели процессора, логической топологии, памяти и доступных ISA.
- Ограниченные CPU-, memory- и numerical workloads с повторами и checksum.
- JSON-отчёты pytyliki.report.v1 для дальнейшего анализа.
- Проверка исходного кода и диагностики без скрытого запуска внешних инструментов.
- Переносимое ядро C11 и CLI; Win32 workstation является отдельной desktop-целью.

## Инженерия с понятными границами

Pytyliki работает в режиме чтения по отношению к процессору и прошивке:

- Не меняет регистры CPU, affinity, планирование, напряжение или частоту.
- Не устанавливает драйверы, не прошивает firmware и не меняет настройки устройств.
- Примеры MMIO, регистров и DMA используют fake/test backends, а не физический доступ к оборудованию.
- Результаты зависят от машины, сборки, условий и нагрузки; это не гарантии реального времени и не универсальный рейтинг.
- ARM64 и непроверенные платформы не заявляются как сертифицированные.

## Начало работы

**Требования:** CMake 3.16+, компилятор C11 (MSVC, GCC или Clang) и Git.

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

## Возможности

- **CPU:** идентификация процессора, топология, ISA и проверки extended-state ОС.
- **Benchmarks:** повторяемые серии, warm-up, checksums и integrity reporting.
- **Memory:** ограниченная диагностика распределения и memory workloads.
- **Numerics:** арифметические инструменты с явными границами представления.
- **Reports:** структурированные JSON-конверты с версионированными схемами.
- **Developer tools:** инспекция исходного кода, диагностика, trace и hardware-lab workflows.

## Сборка и проверка

На GCC или Clang можно включить AddressSanitizer и UndefinedBehaviorSanitizer через опцию PYTYLIKI_ENABLE_SANITIZERS. Текущие CI и native desktop badges ведут к актуальным workflow. Последний проверенный mainline запуск 2026-12-08 показывал ошибку C11 CI и desktop build, тогда как CodeQL завершился успешно. Win32 screenshot workflow также завершился ошибкой при сборке GUI; сохранённый скриншот не является новым capture.

## Исследуйте инструментарий

- [Начало работы](docs/ONBOARDING.md) · [Матрица возможностей](docs/FEATURES.md)
- [Архитектура](docs/ARCHITECTURE.md) · [Границы безопасности и доверия](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Backend Runtime v1](docs/BACKEND_RUNTIME_V1.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md)
- [Engineering governance](docs/ENGINEERING_GOVERNANCE_V1.md) · [Индекс документации](docs/README.md)

## Принципы разработки

Измеряйте только то, что инструмент действительно может наблюдать. Ограничивайте каждую нагрузку. Сохраняйте условия и checksums вместе с результатом. Отличайте симулированные аппаратные контракты от физического доступа.

Перед изменением C ABI, числового поведения или benchmark-контрактов прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Лицензия Pytyliki — [Apache-2.0](LICENSE).