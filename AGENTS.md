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

Use the [VHS Language Work Router v1.1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/LANGUAGE_WORK_ROUTER_V1.md), central registry and this repository's `.vhs/workstream-map.v1.json` before every non-trivial task. Validate the local map with `.vhs/workstream-map.v1.schema.json`.

- The three workstreams are Language Engineering, Hardware & Native Engineering, and Domain & Integration Engineering. Every task has exactly one primary workstream, one primary repository and one primary language track.
- Pytyliki is the ecosystem's low-level systems language and the default implementation owner for generic processor, memory, ISA/SIMD, ABI and bounded native-mechanism work.
- For a broad “улучшить железо” request, select Pytyliki first; Reaper owns general policy/contracts, DAK owns OS/kernel/boot/device integration, and OPlague supplies only read-only device/package evidence when needed.
- When the task is language development, inspect the actual pipeline gap (grammar, lexer, parser, AST, semantics, typed Hardware IR, backend, tooling, conformance) and implement the earliest verified blocker. Current structural syntax support is not a full semantic compiler or physical hardware backend.
- Oplag is the cloud-oriented language track; Ventu is syntax-oriented; Reaper owns general-purpose application/compiler semantics; Ynifed owns decision-context history. Do not move those domain artifacts into Pytyliki.
- Keep hardware discovery read-only by default. MMIO, DMA, firmware and privileged writes require separate capability, authorization, recovery and target-specific evidence.
- Treat path anchors as discovery hints. Preserve one canonical owner per artifact, ABI, serialized formats and migration gates; do not create artificial directories or mass-move files.
## Reaper + Pytyliki-only target

- Pytyliki is the target language for native systems, processor, device, memory and compute behavior. Reaper owns application/domain policy and orchestration.
- New executable product logic and canonical tests across the ecosystem use Reaper or Pytyliki only. Do not add new Python, C/C++, Rust, JavaScript/TypeScript, Lua, Java, Go, PowerShell or shell-program runtimes.
- The current C11 core/ABI and Python support tools are bootstrap/compatibility sources. Keep them only while required for parity; do not represent them as the final Pytyliki language implementation.
- Change existing C11 bootstrap code only when needed to preserve the bootstrap or migration bridge; each such change must name its Pytyliki replacement and retirement gate.
- Reaper requests native work through explicit versioned contracts. Do not move application policy into Pytyliki or expose hardware through undocumented paths.
- Treat JSON schemas/data, Markdown and declarative build/workflow configuration as data/configuration, not as permission to embed third-language programs.
- Preserve ABI, numeric precision, ordering, threading, ownership and serialized formats. Inspect callers and tests before changing a public boundary.
- Keep hardware operations bounded and capability-gated. No hardware effect is implicit; write/erase/protection operations require a separate explicit capability and recovery plan.

## Ivan-VHS naming

Apply the [Ivan-VHS Naming Standard v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_NAMING_STANDARD_V1.md) to code and repository structure. For each candidate rename, record A/B/C alternatives, the selected name, rationale, semantic invariant, compatibility impact, affected callers and verification. Preserve established language idioms, domain terminology, public contracts and repository-specific boundaries; do not rename for decoration.
## ASCII-first source syntax

- First-party DSL syntax, identifiers and keywords that users type must use ASCII words and ordinary keyboard punctuation only.
- Prefer lower-case English words and space-separated phrases; do not require Unicode glyphs, mathematical symbols, case-only distinctions or punctuation sequences such as ^^^ or //*.
- UTF-8 remains allowed in comments, documentation, UI labels and quoted text where the format supports it.
- A syntax version change must update the parser, AST schema, examples, tests, bridge validators and downstream consumers together.

## Ivan-VHS Engineering Operating Profile (2026-12-04)

This section translates the owner's durable engineering preferences into repository behavior. It supplements—not replaces—this repository's architecture, safety policy, language profile, contribution guide, and release gates. Local contracts take precedence whenever a general ecosystem ambition conflicts with verified repository reality.

### Design intent

- Think in systems and interfaces: optimize the whole ecosystem while keeping each repository a bounded, independently testable component.
- Favor depth, precision, craftsmanship, useful originality and durable capability over superficial feature count, code volume, branding changes or inflated claims.
- Treat ambitious goals as a sequence of small, complete vertical slices. Every slice must have a concrete user/developer outcome, an owner, explicit inputs/outputs, a contract and an executable acceptance check.
- Preserve context without bloating it: maintain concise architecture maps, decision records, current-state/evidence ledgers and next-action notes. Read the smallest authoritative sources needed for the task; do not reconstruct architecture from stale chat or assumptions.
- Prefer automation, reproducible tooling, strong diagnostics, tests and documentation that reduce future cognitive load and make progress inspectable.

### Execution and prioritization

1. Inspect the real repository, working state, ownership map, dependency graph, contracts, tests and CI before editing.
2. Rank work by user value, risk reduction, dependency leverage, maintainability and evidence—not by novelty or apparent size.
3. Make the smallest semantically complete change that advances the larger roadmap. Avoid unrelated refactors, speculative frameworks and parallel edits to shared contracts.
4. Complete a vertical slice end-to-end where feasible: implementation, negative/boundary tests, integration, docs and automated verification.
5. When a broader capability is not yet supportable, implement and verify the strongest bounded slice; document the precise gap and next dependency rather than simulating completion.
6. Use parallel contributors only for genuinely independent work with frozen interfaces, separate file ownership and an integration test. The coordinator owns contract reconciliation and final verification.
7. Repair failures by root cause. After repeated attempts reveal an external or architectural blocker, stop looping, preserve logs and report the reproducible blocker and recovery path.

### Quality and completion invariants

- Every change must preserve or improve architectural clarity, reliability, security, reproducibility, modularity or developer efficiency; explain the trade-off when it cannot.
- Keep public API/ABI, syscall, file-format, numerical, timing and hardware contracts versioned and regression-tested.
- Distinguish implemented, tested, experimental, simulated, host-dependent and planned capabilities. Never infer production readiness from a manifest, mock, UI preview or successful metadata check.
- No fake tests, empty handlers, unverified success claims, silent error swallowing, needless mass renames or generated-file edits without updating their source of truth.
- Keep user data and existing repository changes safe; review the full diff and verify the resulting branch/PR/CI state before reporting.
- A task is complete only when its stated acceptance criteria pass or the remaining blocker is precisely documented with evidence, impact and a concrete next step.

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
