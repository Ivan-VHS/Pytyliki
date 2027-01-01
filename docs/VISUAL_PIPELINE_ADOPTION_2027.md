# Visual Pipeline Adoption — Pytyliki

**Role:** hardware capability discovery and reproducible performance evidence. Pytyliki is not a renderer and must not silently install, tune or reconfigure graphics drivers.

## Adopted work

- Add a read-only graphics capability inventory when a platform provider is available: GPU/adapter identity, API level, dedicated/shared memory, feature flags, shader-model or Vulkan capability, available ray-tracing/mesh-shader support, and driver metadata.
- Separate reported hardware facts from inferred performance tiers. Missing vendor data remains unknown, never guessed.
- Provide bounded CPU/GPU microbenchmarks with warm-up, repetition count, percentile frame-time reporting, thermal/power observations where available, and deterministic test scenes.
- Export a machine-readable capability receipt that DAK, HopeYouRise, Potreby and Builder-UPT can consume without making privileged host changes.
- Keep GPU diagnostics read-only; no automatic driver installation, overclocking, registry modification or firmware update.

## Acceptance gates

1. Every capability field records its provider and collection status.
2. Unsupported metrics remain null/unknown, not zero.
3. Repeated runs report the same configuration identity while preserving measured variance.
4. Benchmarks enforce resource and time limits and never alter system policy.
5. Output can classify Economy / Standard / High / Cinematic eligibility without claiming unsupported effects.

## Dependencies

The shared feature vocabulary is defined by DAK's graphics capability contract. Pytyliki provides evidence to it; it does not own shader code or game assets.
