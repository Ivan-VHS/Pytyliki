# Pytyliki modules

This directory contains bounded native modules and integration adapters owned by Pytyliki.

Keep processor discovery, diagnostics, and hardware-facing capabilities read-only by default. Each module should document its public C API, resource bounds, error behavior, and the tests that exercise it. Audio generation and DSP modules are owned by VentuSample, not this repository.

Start with the [project architecture](../ARCHITECTURE.md) and the [module contracts](../docs/README.md).
