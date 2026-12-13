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

## ADP domain ownership and boundary enforcement (mandatory)

Treat `docs/REPOSITORY_BOUNDARIES_ADP_V1.md` as this repository's local ownership manifest and the [Adaptive Distillation and Domain Ownership Standard v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/ADAPTIVE_DISTILLATION_AND_DOMAIN_OWNERSHIP_V1.md) as the cross-project authority.

- This repository owns only the domain and artifacts listed under **Owns** in its local boundary document.
- Route every non-trivial task to exactly one primary repository. Add a secondary repository only for a named, versioned producer/consumer contract.
- The default relationship between repositories is `none`; no all-to-all graph is implied.
- Do not copy peer source trees, create shadow schemas/runtimes, mutate peer databases, or introduce an undocumented runtime dependency.
- Do not add generic mirrored directories or retain duplicate domain modules merely because a neighboring repository has them.
- When a feature belongs to another owner, route the task to that repository; implement only a thin local adapter when the contract explicitly permits it.
- Update the local boundary document when an owned interface changes. Ownership transfers require the canonical policy/registry and affected contracts to change in the same reviewed operation.
- Do not claim a planned or specified-only relationship is implemented. Record source revision, version and verification evidence for every accepted cross-repository artifact.

## ADP domain ownership and boundary enforcement (mandatory)

Treat `docs/REPOSITORY_BOUNDARIES_ADP_V1.md` as this repository's local ownership manifest and the [Adaptive Distillation and Domain Ownership Standard v1](https://github.com/Ivan-VHS/Reaper/blob/adp/domain-boundaries-20261213/docs/ADAPTIVE_DISTILLATION_AND_DOMAIN_OWNERSHIP_V1.md) as the cross-project authority.

- This repository owns only the artifacts listed under **Owns** in its local boundary document.
- Route every non-trivial task to exactly one primary repository. Add a secondary repository only for a named, versioned producer/consumer contract.
- The default relationship between repositories is `none`; no all-to-all dependency graph is implied.
- Do not copy peer source trees, create shadow schemas/runtimes, mutate peer databases or introduce undocumented runtime dependencies.
- Do not create generic mirrored directories or retain duplicate domain modules merely because a neighbor has them.
- When a feature belongs to another owner, route it there; implement only a thin local adapter when the contract explicitly permits it.
- Ownership transfers require the canonical policy/registry, producer-consumer contracts and affected local boundary documents to change together in a reviewed operation.
- Never claim a planned/specification-only edge is implemented. Record source revision, interface version and verification evidence for accepted cross-repository artifacts.
