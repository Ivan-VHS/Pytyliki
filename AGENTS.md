# Repository-wide coding agreement

Write code that reads like careful, idiomatic work maintained by a person.

- Choose names that explain a value's role and a function's responsibility.
- Prefer direct control flow and small, cohesive functions over clever compression.
- Add an abstraction only when it removes real duplication or gives a concept a clear home.
- Keep comments for intent, constraints, trade-offs, and non-obvious decisions; do not narrate each line.
- Keep error handling explicit and close to the operation that can fail.
- Follow the conventions of the surrounding module instead of imposing a broad rewrite.
- Preserve observable behavior, public APIs, ABI, serialized formats, ordering, timing, numeric precision, threading, and UI behavior unless a task explicitly requires a change.
- Inspect callers and tests before changing a function or data shape.
- Do not mass-rename symbols, split files, or introduce generic frameworks merely to make code look different.
- Do not hand-edit generated, vendored, or fixture files unless their source of truth is also updated.
- Make focused changes, review the complete diff, and run the narrowest relevant tests plus the project test suite when practical.
- Format changed files with the repository's formatter; apply repository-wide formatting only in reviewed batches with a clean baseline and test coverage.

See `docs/HUMAN_CODE_STYLE.md` for the repository's full style and safety rules.

## VHS three-workstream routing (mandatory)

Use the [VHS Language Work Router v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/LANGUAGE_WORK_ROUTER_V1.md) and its [machine-readable registry](https://github.com/Ivan-VHS/Reaper/blob/main/.vhs/language-work-router.v1.json) before every non-trivial cross-language or hardware task.
Read this repository's local `.vhs/workstream-map.v1.json` and validate it with the mirrored `.vhs/workstream-map.v1.schema.json`; local scope refines the central route but never overrides canonical language ownership.

- Classify the task as exactly one primary workstream: Language Engineering, Hardware & Native Engineering, or Domain & Integration Engineering. Add another stream only for a concrete, versioned cross-repository boundary.
- For a broad request such as “улучшить железо”, Pytyliki is the default primary repository and native implementation target. Refine the target from source and evidence before changing code.
- Keep Reaper as owner of general policy, compiler semantics and cross-project orchestration. Route read-only device/driver/package evidence to OPlague; route offline audio DSP to VentuSample; route decision snapshots and durable rationale to Ynifed.
- A Pytyliki language/toolchain proposal, parser slice, fake backend or schema is not evidence of a complete compiler or physical hardware backend. Check the live feature matrix and tests.
- Keep hardware discovery read-only by default. MMIO, DMA, firmware and privileged writes require separate capability, authorization and recovery contracts.
- Treat registry path anchors as navigation hints. Preserve module ownership, public ABI and existing migration/compatibility gates; do not mass-move files to create artificial workstream directories.

## Reaper + Pytyliki-only target

- Pytyliki is the target language for native systems, processor, device, memory and compute behavior. Reaper owns application/domain policy and orchestration.
- New executable product logic and canonical tests across the ecosystem use Reaper or Pytyliki only. Do not add new Python, C/C++, Rust, JavaScript/TypeScript, Lua, Java, Go, PowerShell or shell-program runtimes.
- The current C11 core/ABI and Python support tools are bootstrap/compatibility sources. Keep them only while required for parity; do not represent them as the final Pytyliki language implementation.
- Change existing C11 bootstrap code only when needed to preserve the bootstrap or migration bridge; each such change must name its Pytyliki replacement and retirement gate.
- Reaper requests native work through explicit versioned contracts. Do not move application policy into Pytyliki or expose hardware through undocumented paths.
- Treat JSON schemas/data, Markdown and declarative build/workflow configuration as data/configuration, not as permission to embed third-language programs.
- Preserve ABI, numeric precision, ordering, threading, ownership and serialized formats. Inspect callers and tests before changing a public boundary.
- Keep hardware operations bounded and capability-gated. Read-only is the default; write/erase/protection operations require a separate explicit capability and recovery plan.

## Architectural naming

Apply [Infernal Style naming standard](docs/INFERNAL_NAMING_STANDARD.md) to code and repository structure. For every candidate rename, record the A/B/C alternatives, selected name, rationale, compatibility impact and verification. Preserve established language conventions, public contracts and repository-specific boundaries; do not rename for decoration.

## ASCII-first source syntax

- First-party DSL syntax, identifiers and keywords that users type must use ASCII words and ordinary keyboard punctuation only.
- Prefer lower-case English words and space-separated phrases; do not require Unicode glyphs, mathematical symbols, case-only distinctions or punctuation sequences such as ^^^ or //*.
- UTF-8 remains allowed in comments, documentation, UI labels and quoted text where the format supports it.
- A syntax version change must update the parser, AST schema, examples, tests, bridge validators and downstream consumers together.

## NEXT-10 Development Forecast (mandatory)

For every non-trivial coding, architecture, debugging, migration, research-tooling or release task, follow [NEXT-10 Development Forecast](NEXT10_DEVELOPMENT_FORECAST.md). Before writing, forecast ten evidence-backed, project-specific next stages; execute only ready work; refresh the rolling horizon after discoveries and milestones. Track dependencies, acceptance gates, confidence, risks and Known/Inferred/Unknown. Never present predictions as completed work or fabricate verification. Preserve this repository's existing domain, language, architecture and safety rules.

## NEXT-10 is an execution loop, not a prediction-only plan

For every requested substantial task, immediately execute the first ready forecast stage, verify it, inspect the resulting repository state, regenerate the next ten stages, and execute the newly ready work. Repeat this cycle in the same task until the requested outcome is delivered or a genuine blocker / safety boundary / execution limit is reached. Do not stop after writing a forecast or after one stage merely because the horizon was refreshed. Implement predicted work, run checks, repair failures and reforecast from evidence. Report implementation and verification truthfully. Ordinary reversible repo edits are within the user's requested work; destructive, release, deployment, publishing, credential-sensitive or risky hardware actions still require appropriate approval.

## Quality, clarity and diagnostic integrity

Apply [Quality and Clarity Assurance](docs/QUALITY_AND_CLARITY_ASSURANCE.md) to native mechanisms, measurements, memory, buffers and DSP. Verify units, limits, overflow, ownership, determinism and signal integrity with exact reference vectors. Preserve the Reaper/Pytyliki language boundary; do not add third-language validators or runtime dependencies to automate this standard.

## AutoForge native-mechanism hardening

Use the [VHS AutoForge Ecosystem Hardening Standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/AUTOFORGE_ECOSYSTEM_HARDENING_V1.md) as the cross-repository adoption map. Apply the Pytyliki section only; keep Reaper policy and DAK OS ownership outside this repository.

- Specify ownership, widths, alignment, capacity, errors and versioning for every public native ABI boundary.
- Validate ISA support separately from OS-enabled execution state. Never execute unsupported hardware instructions as part of discovery.
- Use checked bounds, explicit numerical/overflow semantics, deterministic reference vectors and reproducible benchmark evidence.
- Keep hardware read-only by default; require separate explicit capabilities and recovery plans for write, erase, firmware and protection operations.
- Treat the current C11/Python compatibility code as migration scaffolding until a Pytyliki replacement passes ABI and behavior parity.


## Every user message is a repository implementation task (mandatory)

Treat every incoming user message that expresses a requirement, correction, defect, feature, product decision, UX direction, or engineering feedback as work to be reflected in the relevant authoritative repository during the same task. Do not stop at acknowledgement, analysis, architecture commentary, a roadmap, or a proposed patch in chat.

- Convert feature requests into executable source and regression tests.
- Convert bug reports into reproduction, a regression test, a root-cause fix, and verification.
- Convert architecture and product decisions into enforceable contracts, implementation, and tests.
- Convert explanation/status requests into repository-side diagnostics, queries, validation or reporting code where a useful executable result is warranted.
- Keep documentation/configuration/CI tasks grounded in working scripts, schemas, tests or workflows. Never add decorative stubs merely to force a code change.
- Select the repository and module from the request and this repository's ownership boundaries. Preserve public APIs, ABI, formats, licenses, compatibility and product safety.
- Inspect before editing. Make focused, reviewable changes. Never overwrite unrelated work.
- Run the relevant checks; state exact changed files, commits/PRs, commands and real results. Never invent verification.
- If permissions, missing source or a genuine blocker prevents a repository change, provide the most useful grounded executable artifact and state the blocker explicitly. A chat-only acknowledgement is not task completion.

## Ivan-VHS portfolio identity (mandatory)

The canonical parent wordmark is exactly **Ivan-VHS**. Use the repository's `assets/ivan-vhs-brand.svg` lockup in authored public-facing portfolio surfaces and preserve the shared near-black `#090A0C`, signal-yellow `#FFD400`, warm-white `#F5F2E9`, and muted-grey `#A6A6A6` palette where the parent signature is shown.

- Keep this product's own name, visual symbol, audience, license, scope and maturity claims primary. Ivan-VHS is the portfolio/publisher endorsement, never a product rename.
- Use the exact spelling `Ivan-VHS` in authored UI, artwork, documentation and metadata intended for people.
- Keep `Ivan-VHS` unchanged in GitHub owner names, repository URLs, clone URLs, source provenance and other machine identifiers that require the account namespace.
- Do not introduce third-party vendor marks, assistant/provider names, or external product branding as this project's identity. Describe genuine protocol compatibility neutrally and retain accurate vendor setup/attribution where technically or legally required.
- Do not alter third-party licenses, notices, attribution, trademarks, SDK ownership, or copied/vendor assets in order to make the portfolio look self-authored.
- New product artwork must match the parent palette and engineering-grid language while retaining a distinct product-specific symbol and descriptor.
