# Legacy ecosystem adoption — Pytyliki

**Purpose:** Adapt the older ToolNG, Kloz, SaintSI and BlopScore concepts into the current C11/Win32/CLI diagnostics workstation without creating a second system toolkit.

## Canonical ownership

- **ToolNG** is folded into Pytyliki's read-only diagnostics and measurement workbench. Current evidence includes `tools/sysmon_pulse.py`, `tools/pytyliki_watch.py`, the measurement/report model and the existing C ABI contracts. It is not a second launcher or an unrestricted system-administration shell.
- **Kloz** is treated as a historical core-utility concept. Individual utilities are admitted only after a source-path and behavior audit. They must not duplicate standard-library facilities or existing tools.
- **SaintSI** contributes the historical host-tested C11 core direction. Reuse the current C11 source/build/test conventions and narrow ABI boundaries; do not import a parallel generic runtime.
- **BlopScore** is adapted as hardware measurement and reporting, not as fabricated telemetry. Read-only hardware data stays in Pytyliki; Mora may present reports but does not own the measurement implementation.

## Existing implementation to reuse

| Legacy idea | Current canonical evidence | Decision |
|---|---|---|
| ToolNG system monitor | `tools/sysmon_pulse.py`, `tools/pytyliki_watch.py`, `docs/SYSMON_PULSE.md`, `docs/REPLACEMENT_TOOLS.md` | Extend these implementations and their report contracts. |
| SaintSI native core | `src/`, `include/`, `CMakeLists.txt`, `tests/` and existing C ABI documentation | Keep C11 ABI and host tests; do not create a second core library. |
| BlopScore hardware console | Existing telemetry/measurement reports and platform adapters | Keep provider provenance, unsupported sensors and missing readings explicit. |
| Kloz utilities | Current `tools/` and `src/` inventory | Reconcile by behavior before adding a new command. |

## Recovered command backlog

The machine-readable source is [`../catalogs/legacy-utility-candidates.v1.json`](../catalogs/legacy-utility-candidates.v1.json). It retains the historical names as **candidates**, not as shipped features. Each entry starts as `historical_candidate` / `not_verified`. No tool may be promoted merely because its name appears in the list.

In particular, process launch, namespace changes, page-cache dropping, binary patching, deletion, permission changes, service control, file writes, stream interception and policy-generation tools require explicit effect review. Dry-run or read-only behavior is the default. A CLI name does not grant privilege.

## Admission pipeline

1. Search existing source and tests by command, API and behavior. If the capability exists, link to it rather than cloning it.
2. Assign one owner module and a stable command ID.
3. Specify arguments, output schema, exit codes, resource limits, platform support and read/write classification.
4. Add positive, negative, malformed-input, limit and failure tests using fixtures; never require privileged CI.
5. Implement the tool in C11 or the existing approved host language, keeping platform adapters separate.
6. Add a user-facing command only after source, tests, docs and supported-target CI agree.

## Non-goals

- No automatic kernel tuning, clock/voltage/firmware writes or driver installation.
- No silent privilege escalation, shell interpolation or arbitrary imported-code execution.
- No synthetic measurements represented as live hardware readings.
- No duplicate audio or DSP modules; audio ownership remains exclusively in VentuSample.
- No claims of implementation based on a roadmap row or a design concept.

## Verification

The JSON catalogue is validated by `python tools/validate_legacy_utility_catalog.py`; its tests are part of the repository's normal unittest discovery. A valid catalogue proves only that the recovery inventory is well-formed, not that its candidate tools are implemented.

## Implemented utility from the recovered backlog

`hex-diff` has an initial C11 implementation in this branch:

- API: `src/hex_diff.h` / `src/hex_diff.c`
- CLI: `pytyliki-hex-diff LEFT RIGHT [--max-rows N]`
- Build target: `pytyliki-hex-diff`
- Regression test: `tests/test_hex_diff.c` / CTest `pytyliki-hex-diff-readonly`
- Contract: streaming read-only comparison; fixed 4 KiB buffers; full scan despite capped output; explicit EOF-side reporting; no patching or file mutation.

The catalogue records this as `accepted` / `partial` until the exact branch CI completes. The remaining names stay `historical_candidate` / `not_verified`.

## Audio ownership correction

The historical C11 audio signal-analysis and numeric genre-profile module has been moved to the exclusive audio owner, [VentuSample PR #500](https://github.com/Ivan-VHS/VentuSample/pull/500), under `src/analysis/`. The source, public ABI, focused tests and example were ported with the `ventusample_audio_*` namespace. The Pytyliki branch removes the former `audio_dsp` / `audio_genre` library, its CTest targets, example and stale audio CLI flags. Pytyliki retains processor inspection and system diagnostics; it does not own audio/DSP implementation.
