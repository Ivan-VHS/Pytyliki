# Pytyliki — Visual Help Atlas

> A short reader's map for the native C11 systems workbench. This page separates working documentation from concept artwork and keeps implementation claims bounded.

## At a glance

Pytyliki inspects host CPU and memory capabilities, runs bounded measurements, supports Embedded C workflows, and presents versioned reports. The native compiler path is a partial bootstrap, not a complete or self-hosted compiler.

## Visual reference

![Pytyliki visual concept board](docs/uiux/concept-board.svg)

This is a **concept reference**, not a screenshot of a running build. For architecture artwork, see [the C11 architecture map](assets/pytyliki-architecture.svg) and [the project banner](assets/pytyliki-banner.svg).

## How the parts fit

```mermaid
flowchart LR
  A[Host and project inputs] --> B[Bounded inspection]
  B --> C[Pytyliki C11 core]
  C --> D[Versioned reports]
  C --> E[Workbench and Embedded C flows]
  F[Tests and conformance] --> C
```

## Quick help

1. Start with [Getting started](GETTING_STARTED.md).
2. Use [Architecture](ARCHITECTURE.md) to understand boundaries and [Project Atlas](PROJECT_ATLAS.md) to navigate modules.
3. Use [FAQ](FAQ.md) for common questions and [Support](SUPPORT.md) when a reproducible issue remains.
4. Treat reports as measurements with explicit limits; do not interpret a detected capability as a guarantee of peak performance.

## Useful links

[README](README.md) · [Getting started](GETTING_STARTED.md) · [Architecture](ARCHITECTURE.md) · [FAQ](FAQ.md) · [Support](SUPPORT.md) · [UI/UX documentation](docs/uiux/)