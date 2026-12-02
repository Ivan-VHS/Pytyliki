# Pytyliki Iron Syntax v2

**Canonical owner:** Pytyliki  
**Version:** 2.0.0  
**AST schema:** pytyliki.iron-syntax-ast.v2  
**Status:** exact vocabulary and line-oriented syntax validation; semantic execution is not defined

Iron Syntax v2 replaces the original punctuation-heavy markers with ordinary lower-case ASCII words. Every record can be entered from a standard desktop or phone keyboard. There are no sigils, punctuation suffixes, case-sensitive shout forms or decorative token sequences.

## Canonical record catalogue

| ID | Exact source line | Concept | Family |
|---:|---|---|---|
| 0 | begin iron | iron | boundary |
| 1 | core | core | section |
| 2 | system | system | section |
| 3 | stop option | option | control |
| 4 | level | level | control |
| 5 | selective | selective | control |
| 6 | operation | operation | control |
| 7 | massive | massive | modifier |
| 8 | start | start | boundary |
| 9 | new work | new work | modifier |
| 10 | concrete | concrete | modifier |
| 11 | utility | utility | directive |
| 12 | unify | unify | directive |
| 13 | setup branch pass | branch pass | directive |
| 14 | hyper tournament | hyper tournament | modifier |
| 15 | based rules | based rules | directive |
| 16 | level jump to run | jump to run | control |
| 17 | true connective | connective | operator |
| 18 | version | version | metadata |
| 19 | verified | verified | metadata |

Record IDs and family assignments are preserved from v1. Names and source phrases are normalized for reliable typing. Metadata marker is set to the plain value none; no source marker is required.

## Grammar

    iron_document = { blank_line | iron_record, line_ending } ;
    iron_record = "begin iron" | "core" | "system" | "stop option"
                | "level" | "selective" | "operation" | "massive"
                | "start" | "new work" | "concrete" | "utility"
                | "unify" | "setup branch pass" | "hyper tournament"
                | "based rules" | "level jump to run" | "true connective"
                | "version" | "verified" ;
    blank_line = { " " | horizontal_tab }, line_ending ;
    line_ending = LF | CRLF | CR ;

Each non-empty line is exactly one record. Case is lower-case and exact. Horizontal spacing between words is flexible. Blank lines are ignored. Record order and repetition are preserved. Unknown words, punctuation suffixes, additional tokens, mixed case and multiple records on one line are rejected.

## AST and limits

The parser emits pytyliki.iron-syntax-ast.v2 with a stable numeric record ID, name, exact phrase, concept, marker value none, family and source location. The existing limits remain 64 KiB and 4,096 records. The core parser uses caller-owned storage and performs no allocation.

## Runtime and hardware boundary

Version 2 formalizes spelling and structural recognition only. It does not define the runtime meaning of a record. Parsing must not execute code, authorize MMIO/DMA, change privilege, clocks or voltage, emit instructions, synthesize RTL, load drivers or write devices. A parsed record is data, not authorization.

## CLI

    pytyliki-iron --catalog
    pytyliki-iron --check examples/iron.syntax
    pytyliki-iron --ast-json examples/iron.syntax
    pytyliki-iron --check - < examples/iron.syntax

## Migration from v1

The original v1 spellings remain documented in IRON_SYNTAX_V1.md but are not accepted by the v2 parser. Update source lines to the matching v2 catalogue entry. Numeric IDs remain stable, while the AST schema and version identify the new phrase set.
