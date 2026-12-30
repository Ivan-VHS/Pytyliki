# Pytyliki

<p align="center"><strong>C11 HOST INTELLIGENCE / EMBEDDED WORKBENCH</strong></p>
<p align="center">[English (US)](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)</p>
<p align="center"><sub>SOVEREIGN EDITION 2027 · PYTYLIKI</sub></p>

## 1. 🜏 ONTOLOGICAL CONTRACT

Pytyliki is an evidence instrument for the local machine: it inspects what the host exposes, measures bounded workloads, and preserves the conditions behind every result.

## 2. ⚔️ SOVEREIGNTY DECLARATION

Inspection and core workloads are designed for local execution. No cloud account or telemetry service is required for the documented core path. Windows desktop facilities and user-installed Embedded C toolchains remain explicit host dependencies. This is controlled locality, not zero-dependency theater.

## 3. 🩸 BLOOD PACT SPEC

- Never label a CPU software fallback as a physical GPU.
- Keep benchmark bounds and result checksums explicit.
- Version structured output as `pytyliki.report.v1`.
- Separate host-reported capabilities from measured performance.
- Never generalize one host's result to another machine.

## 4. 🔮 STAGE Ω ROADMAP

Current: reliable host inventory and bounded workloads. Next: stronger evidence bundles and target profiles. Ω: portable, replayable host-capability records with provenance; device-specific claims remain gated by real hardware validation.

## 5. ⚙️ BOOTSTRAP CHAIN

CMake configures the portable C11 core; the user's compiler builds it. Windows Workbench and Embedded C are separate host-facing surfaces. No self-hosting compiler or dependency-free binary is claimed.

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## 6. 🛡️ THREAT MODEL MATRIX

| Threat surface | Control / response | Limit |
|---|---|---|
| Unbounded benchmark input | Validate parameters and clamp workload size before execution. | A result applies only to the workload actually measured. |
| Host capability overclaim | Record feature evidence and provenance separately. | Host-reported ISA does not prove availability to every process. |
| Report schema drift | Use the versioned `pytyliki.report.v1` contract. | Consumers must reject unsupported schema versions. |

## 7. 📐 CONFORMANCE VECTORS

The conformance route combines CMake build, CTest, host-inspection fixtures, bounded workload checks, and report-schema validation. No fixed pass-rate promise is made without the matching CI run.

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
python -m pytest
~~~

The commands below define the reproducibility route. They are not a universal pass-rate promise; use the CI run attached to the exact commit for current status.

## 8. 🗣️ ERROR DIALECT

The diagnostic surface preserves command context and stable Pytyliki identifiers from the `PYT-E` family where defined. Keep the original code and actionable detail; never infer semantics from a number alone.

Preserve subsystem, operation, input context, native error details, and actionable recovery guidance. Stable numeric codes are used only where the project actually defines them; no code family is invented here.

## 9. 🧬 ABI / TYPE ALGEBRA

The primary report boundary is versioned JSON `pytyliki.report.v1`. Embedded C target profiles and linker memory reports remain distinct from host inventory. Measurements carry units and provenance; unknown hardware facts remain unknown.

## 10. ⏳ TEMPORAL ANCHOR

- **Anchor date:** 2026-12-28
- **Baseline commit:** `1a88700fbced15a7c7a20150b46d43e31b5280d5`
- **Git tree object:** `3796c0c0836cdaa2d05530d84895712195ca48da`
- **Digest semantics:** native Git object ID; not relabelled as SHA-3 or a release signature.

The commit and Git tree IDs below identify the exact baseline snapshot used for this README rewrite. They are native Git object identifiers, not a fabricated SHA-3 digest or a claim of a signed release.

## 11. 🎭 AESTHETIC ARCHETYPE

Dark Architect / Instrument Panel: graphite surfaces, strict alignment, compact technical typography, restrained signal accents, and no fabricated telemetry. The README adopts the Sovereign editorial system; the Workbench keeps its actual product palette.

## 12. 🔄 ECOSYSTEM SYMBIOSIS

Pytyliki supplies host-profile evidence to Reaper and Embedded C workflows. DIND and other consumers may read versioned reports; this does not turn Pytyliki into a cloud benchmark service.

## 13. 🪦 ANTI-PATTERNS GRAVEYARD

No fake GPU telemetry. No universal benchmark rankings. No unbounded workloads. No claim that the Core frontend is already a production-native compiler. No hidden network upload.

## 14. 📜 LICENSE AS COVENANT

MIT License. Use, modify, and redistribute under the actual MIT terms; preserve copyright and license notices. This README adds no extra restrictions and does not replace third-party notices.

## 15. ✍️ AUTHORIAL SIGNATURE

Repository owner / maintainer handle: `Ivan-VHS`. No personal GPG fingerprint is asserted in this README. Verify commit signatures through GitHub's commit-verification metadata.

**Maintainer seal:** Ivan-VHS · **Repository:** Pytyliki · **Edition:** Sovereign 2027

---

<p align="center"><sub>Cold clarity. Explicit boundaries. Verifiable claims. No decorative promises.</sub></p>
