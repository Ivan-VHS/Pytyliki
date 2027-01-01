# DAK executable integration — Pytyliki

**Repository role:** `read-only-executable-inspector`  
**Format:** DAKEXE 1.0 / `wasm32-wasip1` / `dak-wasi-v1`  
**Lifecycle:** `contract-defined`

## Project contribution

- Input: Local .dak files and bounded metadata
- Input: DAKEXE header and payload digest
- Output: Read-only verification report
- Output: No execution and no host mutation

## Required behavior

- Validate the whole DAKEXE envelope and payload digest before consuming the module.
- Treat declared capabilities as a request, never as an automatic host permission grant.
- Reject native PE, ELF and Mach-O payloads in DAKEXE v1.
- Keep platform-facing APIs behind explicit host adapters.
- Record that SHA-256 establishes integrity only, not publisher identity.

The shared format and C11 tools are maintained in [Ivan-VHS/DAK](https://github.com/Ivan-VHS/DAK/tree/main/formats/dak-exec). A `.dak` file is portable data; the host still needs its own launcher and compatible Wasmtime runtime. This repository contribution defines its role and target contract; it does not claim a completed native platform adapter.
