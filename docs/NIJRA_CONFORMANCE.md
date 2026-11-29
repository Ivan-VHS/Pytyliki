# Nijra conformance in Pytyliki

Pytyliki implements the Reaper-owned Nijra language specification in native C11. The canonical grammar and semantic boundaries are defined in the Reaper repository at docs/NIJRA_LANGUAGE_SPEC.md.

## Role

- Reaper owns the canonical language design, parser contract and future lowering into Reaper IR.
- Pytyliki supplies an independently built, dependency-free C11 checker and numerical execution substrate.
- Both projects accept the same .njr files and the same symbolic/ASCII surfaces.
- A proposition introduced with ⊢ / check is recorded syntax, not a theorem certificate.
- Pytyliki's numeric kernels may later evaluate explicitly supported finite computations; a finite result does not prove a universal geometric identity.

## Initial integration

The first stage provides:
- UTF-8 and symbolic-token validation;
- section, binding, proposition and bounded-repeat syntax;
- a deterministic CLI checker;
- C11 conformance tests for positive and negative examples.

It does not execute .njr programs or implement a general theorem prover. No Python runtime, network access, hidden file I/O or system side effects are introduced by the Nijra component.

## Parity contract

The C11 API is nijra_check(const char *source, NijraError *error). Error codes, source positions, accepted aliases, operator precedence and parser limits must match the Reaper implementation. The conformance tests intentionally include both symbolic and ASCII spellings.
