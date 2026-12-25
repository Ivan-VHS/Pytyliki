#!/usr/bin/env bash
set -euo pipefail

BIN="${1:?usage: verify_elf.sh <path-to-elf>}"

fail() {
    printf 'FAIL: %s\n' "$1" >&2
    exit 1
}

[[ -f "$BIN" ]] || fail "ELF file not found: $BIN"
command -v readelf >/dev/null 2>&1 || fail "readelf is required"

header="$(readelf -hW "$BIN")" || fail "cannot read ELF header: $BIN"
program_headers="$(readelf -lW "$BIN")" || fail "cannot read ELF program headers: $BIN"
notes="$(readelf -nW "$BIN")" || fail "cannot read ELF notes: $BIN"
dynamic_tags="$(readelf -dW "$BIN" 2>/dev/null)" || fail "cannot read ELF dynamic tags: $BIN"

# The gate intentionally accepts only a 64-bit x86-64 PIE (ET_DYN).
grep -Eq 'Class:[[:space:]]+ELF64' <<<"$header" || fail "not an ELF64 binary: $BIN"
grep -Eq 'Machine:[[:space:]]+Advanced Micro Devices X86-64' <<<"$header" || fail "not an x86-64 ELF: $BIN"
grep -Eq 'Type:[[:space:]]+DYN' <<<"$header" || fail "not PIE/ET_DYN: $BIN"

# Reject writable+executable LOAD segments and an executable process stack.
if ! awk '
    $1 == "LOAD" || $1 == "GNU_STACK" {
        flags = ""
        for (field = 7; field <= NF; ++field) {
            if ($field ~ /^0x/) break
            flags = flags $field
        }
        if ($1 == "LOAD" && flags ~ /W/ && flags ~ /E/) rwx = 1
        if ($1 == "GNU_STACK") {
            stack_found = 1
            if (flags ~ /E/) executable_stack = 1
        }
    }
    END { exit (rwx || !stack_found || executable_stack) }
' <<<"$program_headers"; then
    fail "RWX LOAD segment, missing GNU_STACK, or executable stack in $BIN"
fi

awk '$1 == "GNU_PROPERTY" { found = 1 } END { exit !found }' <<<"$program_headers" \
    || fail "missing PT_GNU_PROPERTY in $BIN"
grep -q 'NT_GNU_PROPERTY_TYPE_0' <<<"$notes" \
    || fail "missing NT_GNU_PROPERTY_TYPE_0 note in $BIN"

awk '
    /x86 feature:/ {
        if ($0 ~ /(^|[^[:alnum:]_])IBT([^[:alnum:]_]|$)/) ibt = 1
        if ($0 ~ /(^|[^[:alnum:]_])SHSTK([^[:alnum:]_]|$)/) shstk = 1
    }
    END { exit !(ibt && shstk) }
' <<<"$notes" || fail "missing CET IBT and/or SHSTK property in $BIN"

grep -Eq 'Build ID: [[:xdigit:]]+' <<<"$notes" || fail "missing GNU build-id in $BIN"

if grep -q 'TEXTREL' <<<"$dynamic_tags"; then
    fail "TEXTREL present in $BIN"
fi

awk '$1 == "GNU_RELRO" { found = 1 } END { exit !found }' <<<"$program_headers" \
    || fail "missing GNU_RELRO segment in $BIN"
grep -q 'BIND_NOW' <<<"$dynamic_tags" || fail "missing immediate binding (BIND_NOW) in $BIN"

printf 'PASS: ELF64 PIE + NX stack + RELRO + no TEXTREL + CET (IBT/SHSTK) + Build ID: %s\n' "$BIN"
