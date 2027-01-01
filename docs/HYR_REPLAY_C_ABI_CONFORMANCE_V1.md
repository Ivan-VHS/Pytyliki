# HYR replay C ABI conformance profile v1

## Purpose

This profile gives the Pytyliki C11 diagnostics/workbench a portable, read-only conformance target for HYR replay files. Pytyliki is an independent inspector and test harness; it must not become a second authoritative replay implementation or mutate game state.

## Stable input

The inspector receives a caller-selected byte span and its exact length. It must not discover files by walking arbitrary directories, execute file contents, load scripts, or infer a path from replay metadata. Production file reads remain behind the explicit host provider.

## v1 invariants

- Magic: eight bytes HYRRP1 followed by two NUL bytes.
- Header: exactly 96 bytes, all integer fields little-endian.
- Version: uint32 value 1; flags: uint32 value 0.
- Header offsets 20/24/28 contain tick rate, input count and checkpoint count.
- Offsets 32/40/48 bind game, HYR-runtime and Reaper-policy revisions.
- Offsets 56/64/72/80 bind seed, world ID, initial tick and initial state digest.
- Offset 88 is payload byte count; offset 92 is CRC32.
- Each input frame is 28 bytes; each checkpoint is 16 bytes.
- The complete byte length must equal 96 + input_count*28 + checkpoint_count*16.
- Counts must not exceed 65,536 each; player IDs must be in [0, 7].
- Frames are strictly ordered by (tick, player_id), are after the initial tick, and have monotonically increasing nonzero sequence numbers per player.
- Checkpoints are strictly increasing and after the initial tick.

## Diagnostic result model

A report should distinguish at least: truncated header, invalid magic, unsupported version, reserved flags set, count overflow, inconsistent payload size, extra trailing bytes, checksum mismatch, invalid frame order, duplicate player/tick, invalid sequence, invalid checkpoint order, and valid envelope.

The report should print the three revision identifiers and the seed as fixed-width hexadecimal values. Never present CRC32 success as authorship, authenticity, anti-cheat proof or trusted origin.

## C11 safety requirements

Use fixed-width integer types and checked size arithmetic before pointer addition or allocation. Never cast a byte buffer to a native struct. Decode each field explicitly as little-endian. Reject ranges that overflow SIZE_MAX; do not partially publish parsed records after validation failure. Keep inspection read-only.

## Verification handoff

The authoritative codec remains hyr_replay_encode/decode in HopeYouRise. This document defines an independent diagnostic profile. No performance measurement or Pytyliki binary integration is claimed until a native C11 executable, test fixture and measured target receipt are attached.