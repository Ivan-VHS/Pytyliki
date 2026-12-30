#!/usr/bin/env bash
set -euo pipefail

BINARY="${1:?usage: verify_elf.sh <elf-binary>}"
[[ -f "$BINARY" ]] || { printf 'FAIL: ELF artifact not found: %s\n' "$BINARY" >&2; exit 1; }

for tool in readelf objdump grep awk sed head; do
  command -v "$tool" >/dev/null 2>&1 || {
    printf 'FAIL: required tool not found: %s\n' "$tool" >&2
    exit 2
  }
done

header="$(readelf -hW "$BINARY")"
program_headers="$(readelf -lW "$BINARY")"
dynamic="$(readelf -dW "$BINARY" 2>&1 || true)"
notes="$(readelf -nW "$BINARY")"
disassembly="$(objdump -d -M intel "$BINARY")"

grep -Eq 'Class:[[:space:]]+ELF64' <<<"$header" || {
  echo 'FAIL: expected ELF64'; exit 1;
}
grep -Eq 'Type:[[:space:]]+DYN' <<<"$header" || {
  echo 'FAIL: expected a PIE (ET_DYN) executable'; exit 1;
}
grep -Eq 'Machine:[[:space:]]+Advanced Micro Devices X86-64' <<<"$header" || {
  echo 'FAIL: expected x86-64 ELF'; exit 1;
}

grep -q 'GNU_RELRO' <<<"$program_headers" || {
  echo 'FAIL: PT_GNU_RELRO is missing'; exit 1;
}
stack_flags="$(awk '$1 == "GNU_STACK" { print $(NF - 1); exit }' <<<"$program_headers")"
[[ "$stack_flags" == 'RW' ]] || {
  printf 'FAIL: GNU_STACK must be RW (non-executable), got: %s\n' "${stack_flags:-missing}" >&2
  exit 1
}
grep -Eq 'BIND_NOW|FLAGS.*NOW' <<<"$dynamic" || {
  echo 'FAIL: immediate binding (-z now) is missing'; exit 1;
}

grep -Eq 'Build ID: [[:xdigit:]]{40}$' <<<"$notes" || {
  echo 'FAIL: deterministic SHA-1 Build ID note is missing'; exit 1;
}
grep -q 'IBT' <<<"$notes" || {
  echo 'FAIL: GNU_PROPERTY_X86_FEATURE_1_IBT is missing'; exit 1;
}
grep -q 'SHSTK' <<<"$notes" || {
  echo 'FAIL: GNU_PROPERTY_X86_FEATURE_1_SHSTK is missing'; exit 1;
}

endbr_count="$(grep -c 'endbr64' <<<"$disassembly" || true)"
(( endbr_count >= 2 )) || {
  printf 'FAIL: expected endbr64 at both entry points, found %s\n' "$endbr_count" >&2
  exit 1
}

build_id="$(sed -n 's/.*Build ID: \([[:xdigit:]]\{40\}\).*/\1/p' <<<"$notes" | head -n 1)"
printf 'PASS: ELF64 PIE hardening/CET verified (build-id=%s, endbr64=%s)\n' "$build_id" "$endbr_count"
