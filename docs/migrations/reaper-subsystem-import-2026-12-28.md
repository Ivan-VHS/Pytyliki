# Read-only telemetry subsystem import — 2026-12-28

A narrow Reaper projection module has been added for normalized Windows host telemetry.

The source package's Apache-2.0 license and NOTICE are retained in `licenses/`. Attribution is preserved only where required by the source license; new module names and paths are neutral and do not use the previous product identity.

The module is deliberately not a competing telemetry collector. It receives evidence from the existing native host layer and performs bounded, deterministic calculations and validation in Reaper.

Runtime execution was not available during preparation. Run `tests/reaper/windows_telemetry_projection.rpr` in the repository's Reaper CI harness.
