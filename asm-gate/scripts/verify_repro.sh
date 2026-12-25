#!/usr/bin/env bash
set -euo pipefail

PASS1_BIN="${1:?usage: verify_repro.sh <pass1-bin> <pass2-bin>}"
PASS2_BIN="${2:?usage: verify_repro.sh <pass1-bin> <pass2-bin>}"

for artifact in "$PASS1_BIN" "$PASS2_BIN"; do
  [[ -f "$artifact" ]] || { printf 'FAIL: missing reproducibility artifact: %s\n' "$artifact" >&2; exit 1; }
done
for tool in cmp diff readelf objdump sha256sum sed; do
  command -v "$tool" >/dev/null 2>&1 || {
    printf 'FAIL: required tool not found: %s\n' "$tool" >&2
    exit 2
  }
done

if cmp -s -- "$PASS1_BIN" "$PASS2_BIN"; then
  hash="$(sha256sum -- "$PASS1_BIN" | awk '{print $1}')"
  printf 'PASS: two independent builds are byte-identical (sha256=%s)\n' "$hash"
  exit 0
fi

printf 'FAIL: reproducible build mismatch\n  Pass 1: %s\n  Pass 2: %s\n' "$PASS1_BIN" "$PASS2_BIN" >&2
report_dir="$(mktemp -d)"
trap 'rm -rf -- "$report_dir"' EXIT
cmp -l -- "$PASS1_BIN" "$PASS2_BIN" > "$report_dir/byte-diff.txt" || true
printf '\n--- first byte differences (offset / pass1 / pass2; max 20) ---\n' >&2
sed -n '1,20p' "$report_dir/byte-diff.txt" >&2

printf '\n--- ELF headers, segments, sections and notes diff ---\n' >&2
diff -u \
  <(readelf -hWlS -nW "$PASS1_BIN" 2>&1 || true) \
  <(readelf -hWlS -nW "$PASS2_BIN" 2>&1 || true) >&2 || true

printf '\n--- disassembly diff ---\n' >&2
diff -u \
  <(objdump -d -M intel "$PASS1_BIN" 2>&1 || true) \
  <(objdump -d -M intel "$PASS2_BIN" 2>&1 || true) >&2 || true

exit 1
