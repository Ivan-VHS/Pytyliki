#!/usr/bin/env bash
set -euo pipefail

BIN="${1:?usage: bash tools/verify_elf_hardening.sh <path-to-elf>}"

fail() {
    printf 'FAIL: %s\n' "$1" >&2
    exit 1
}

[[ -f "$BIN" ]] || fail "ELF file not found: $BIN"
command -v readelf >/dev/null 2>&1 || fail 'readelf is required'
program_headers="$(readelf -lW "$BIN")"

if printf '%s\n' "$program_headers" | awk '$1 == "LOAD" && $0 ~ /RWE/ { found = 1 } END { exit !found }'; then
    fail "RWX PT_LOAD segment detected in $BIN"
fi

if ! printf '%s\n' "$program_headers" | awk '
    $1 == "GNU_STACK" { found = 1; if ($0 ~ /RWE/) executable = 1 }
    END { if (!found || executable) exit 1 }
'; then
    fail "GNU_STACK is missing or executable in $BIN"
fi

dynamic_info="$(readelf -dW "$BIN" 2>/dev/null || true)"
if printf '%s\n' "$dynamic_info" | grep -q 'TEXTREL'; then
    fail "TEXTREL detected in $BIN"
fi
if ! readelf -hW "$BIN" | grep -qE 'Type:[[:space:]]+DYN'; then
    fail "ELF is not PIE/ET_DYN: $BIN"
fi

if printf '%s\n' "$dynamic_info" | grep -q '(NEEDED)'; then
    printf '%s\n' "$program_headers" | grep -q 'GNU_RELRO' || fail 'missing GNU_RELRO'
    printf '%s\n' "$dynamic_info" | grep -Eq 'BIND_NOW|FLAGS.*NOW|FLAGS_1.*NOW' || fail 'missing full RELRO binding'
else
    printf 'INFO: freestanding image has no DT_NEEDED entries; RELRO has no dynamic relocation target\n'
fi

printf 'PASS: ELF hardening checks for %s\n' "$BIN"
