# Pytyliki: C11 Processor Systems Workbench

> **Shared style canon:** [Ivan-VHS / Infernal Systems](IVAN_VHS_STYLE_MANIFESTO.md) · [AI context](SYSTEM_CONTEXT.prompt)


> A native C11 workstation for read-only processor discovery, bounded hardware measurements, source diagnostics and typed low-level systems tooling.

**English** · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

## What it does

- Discovers CPU, memory and usable instruction-set capabilities without changing host configuration.
- Runs bounded CPU, memory and matrix workloads for local, hardware-dependent comparisons.
- Inspects supported source files with static diagnostics; inspection does not execute or rewrite the source.
- Provides bounded memory arenas, checkpoints and fixed-block pools.
- Exposes a versioned native C ABI for explicitly configured integrations.
- Includes processor, embedded and hardware-language reference workbenches.

## Technology and platforms

The native core uses C11 and CMake. Python 3 is used for supporting tools; Reaper integrations are explicit and optional. The project targets Windows and Linux, with the desktop workbench focused on Windows.

## Build

Requirements: CMake 3.16 or newer and a C11 compiler.

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Optional Rust EDAC and Reaper integration features are controlled by CMake options. They are not required for the standard native build.

## Scope and limitations

Processor discovery and measurements are observational. The control-policy library validates bounded plans and admission rules; it does not reconfigure CPU topology, change affinity on its own or apply privileged host settings. Embedded profiles are reference models, not a physical-device programmer or firmware flasher.

## Documentation

- [Getting started](GETTING_STARTED.md)
- [Project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Architecture](ARCHITECTURE.md)

## Contributing and license

See [CONTRIBUTING.md](CONTRIBUTING.md) and [SECURITY.md](SECURITY.md). Licensing terms are in [LICENSE](LICENSE).


## Market, enterprise and growth strategy

See the [2027 market positioning, enterprise packaging, SaaS fit, SEO and 90-day growth plan](docs/GROWTH_VISIBILITY_PLAYBOOK_2026.md). It distinguishes current capabilities from commercial roadmap items and defines measurable adoption goals.


## Product site and market operations

- **Public product page source:** [product-site/index.html](product-site/index.html)
- **Quick start, team evaluation and alternatives:** [product-site/guides/](product-site/guides/)
- **Market, demo and enterprise runbook:** [marketing/GO_TO_MARKET_SYSTEM.md](marketing/GO_TO_MARKET_SYSTEM.md)
- **Privacy-safe CRM import template:** [marketing/crm/lead-import-template.csv](marketing/crm/lead-import-template.csv)
- **Search and growth strategy:** [docs/GROWTH_VISIBILITY_PLAYBOOK_2026.md](docs/GROWTH_VISIBILITY_PLAYBOOK_2026.md)

The product site is a static source in this repository. Its quality workflow checks titles, descriptions, headings, structured data, local links and accessibility basics. After this change is merged, enable **Settings → Pages → Build and deployment → Source: GitHub Actions** to publish it. Verify the generated Pages URL before adding canonical URLs, a sitemap or a custom domain. The CRM template contains pseudonymous IDs only; keep contact data in an approved CRM, not in Git.
