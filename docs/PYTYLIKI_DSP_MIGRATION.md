# Pytyliki audio ownership and migration boundary

**Status:** completed in the VentuSample repository  
**Current owner:** VentuSample  
**Pytyliki scope:** processor/ISA discovery, read-only hardware evidence, bounded measurements, memory utilities, metrics, QCS and the explicit native ABI.

## Ownership

VentuSample is the sole owner of creative audio generation, signal processing, sample analysis and audio diagnostics. The remaining Pytyliki C11 audio-analysis, genre-envelope and loudness-compatibility modules have been transferred to VentuSample under `src/compat/pytyliki-dsp/`.

The transfer includes their source, public headers, regression tests, CMake/CTest wiring, example program, documentation, v1 schema and the original Pytyliki MIT license notice. Historical `pytyliki_*` symbols and `pytyliki.audio-loudness.v1` are retained only as compatibility identifiers; they do not change repository ownership.

## Source of truth

- [VentuSample migration record](https://github.com/Ivan-VHS/VentuSample/blob/main/docs/PYTYLIKI_DSP_MIGRATION.md)
- [VentuSample compatibility source](https://github.com/Ivan-VHS/VentuSample/tree/main/src/compat/pytyliki-dsp)
- [VentuSample compatibility tests](https://github.com/Ivan-VHS/VentuSample/tree/main/tests/compat)
- [VentuSample retained v1 schema](https://github.com/Ivan-VHS/VentuSample/blob/main/schemas/pytyliki.audio-loudness.v1.schema.json)

## Boundary

Pytyliki must not reintroduce audio buffers, WAV processing, DSP, loudness measurement, genre-envelope analysis, synthesis, sample generation or audio-device functionality. Generic numeric/processor measurement primitives remain in Pytyliki only when they have no audio-domain ownership or dependency.

Changes to the migrated algorithms and their tests are made in VentuSample. Pytyliki may maintain this ownership record and versioned cross-repository metadata where required, but must not maintain a duplicate implementation.

- **Ownership:** VentuSample owns audio generation and offline DSP; Pytyliki owns processor/system discovery, measured evidence and generic compute/metrics.
- **Execution:** migrated audio code remains offline and buffer-based. This migration does not create real-time audio callbacks, device access, plugin hosting or network processing.
- **Interface:** cross-project reuse is through explicit versioned interfaces and manifests. Do not link private source directories or silently copy the same C implementation into both repositories.
- **Build:** VentuSample compiles the imported module as C11 alongside its C++20 engine; its native tests run in VentuSample CTest.
- **Diagnostics:** audio-specific VNT error IDs and pack-manifest audit are owned and documented in VentuSample.

## Verification and source of truth

The implementation, build graph, tests and detailed migration record are maintained in:

- [VentuSample DSP migration contract](https://github.com/Ivan-VHS/VentuSample/blob/main/docs/PYTYLIKI_DSP_MIGRATION.md)
- [VentuSample source compatibility module](https://github.com/Ivan-VHS/VentuSample/tree/main/src/compat/pytyliki-dsp)
- [Pytyliki feature matrix](FEATURES.md)
- [Pytyliki federation contract](../federation/octa-pyramid.v1.json)

A passing evidence-path check verifies that the ownership record is present; it does not independently certify audio fidelity or real-time behavior. DSP correctness remains governed by VentuSample's CTest and numerical regression evidence.

## Maintenance rule

Changes to the migrated audio implementation are made in VentuSample only. Pytyliki may update this boundary record and the federation contract when a public interface or ownership decision changes, but must not reintroduce a second implementation.

## Audio-analysis ABI ownership update

The additional bounded PCM analysis, genre-envelope comparator and EBU R128 C11 implementation (`audio_dsp`, `audio_genre`, `audio_loudness`) and their test vectors have also been transferred to `VentuSample/src/native_dsp/compat/pytyliki/`. The canonical engine equivalents remain in VentuSample's native analysis modules. Pytyliki no longer builds, tests, installs or advertises these audio modules; the compatibility ABI is maintained by VentuSample while consumers migrate.
