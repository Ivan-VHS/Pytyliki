# Pytyliki × DIND Motion Studio — GPU evidence hand-off

**Status:** specified contract; no live DIND export adapter is activated.

Pytyliki remains the owner of host and hardware characterization. The versioned contract in [gpu-evidence.v1.json](gpu-evidence.v1.json) defines the optional read-only GPU evidence DIND may consume when selecting a Blender render backend.

## Evidence boundary

- Report adapter identity, driver version, VRAM and explicitly reported compute API/capability values.
- Missing or unmeasured values remain unknown; do not infer support.
- A capability report is not a Blender benchmark, compatibility certificate or a promise that a scene fits in VRAM.
- No overclocking, power-limit changes, driver installation or GPU reconfiguration are permitted through this hand-off.

A consumer adapter must validate the contract version, preserve the evidence timestamp and probe version, and treat all fields as advisory. Pytyliki remains the source of truth for host measurements.

## Activation status

This PR adds the shared data contract and ownership documentation only. It does not claim that Pytyliki currently exports a DIND-ready report or that DIND automatically consumes one.
