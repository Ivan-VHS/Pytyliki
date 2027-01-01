#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
scripts="$root/scripts"
tmp="$(mktemp -d)"
trap 'rm -rf -- "$tmp"' EXIT
mkdir -p "$tmp/pass1" "$tmp/pass2" "$tmp/dist"
printf 'same machine bytes\n' > "$tmp/pass1/smoke.bin"
printf 'same machine bytes\n' > "$tmp/pass2/smoke.bin"
"$scripts/verify_repro.sh" "$tmp/pass1/smoke.bin" "$tmp/pass2/smoke.bin"
printf 'tamper\n' >> "$tmp/pass2/smoke.bin"
if "$scripts/verify_repro.sh" "$tmp/pass1/smoke.bin" "$tmp/pass2/smoke.bin" >"$tmp/repro.out" 2>&1; then
  echo 'FAIL: verify_repro accepted different files' >&2
  exit 1
fi
grep -q 'reproducible build mismatch' "$tmp/repro.out"

printf 'release payload\n' > "$tmp/dist/smoke.bin"
"$scripts/verify_hashes.sh" generate "$tmp/dist/SHA256SUMS" "$tmp/dist/smoke.bin"
"$scripts/verify_hashes.sh" check "$tmp/dist/SHA256SUMS"
printf 'corrupt\n' >> "$tmp/dist/smoke.bin"
if "$scripts/verify_hashes.sh" check "$tmp/dist/SHA256SUMS" >"$tmp/hash.out" 2>&1; then
  echo 'FAIL: verify_hashes accepted a modified artifact' >&2
  exit 1
fi

if command -v gpg >/dev/null 2>&1; then
  mkdir -m 700 "$tmp/gnupg"
  export GNUPGHOME="$tmp/gnupg"
  gpg --batch --quiet --passphrase '' --quick-generate-key \
    'Pytyliki ASM Gate Test <asm-gate-test@example.invalid>' ed25519 sign 0
  fingerprint="$(gpg --batch --with-colons --list-secret-keys | awk -F: '$1 == "fpr" {print $10; exit}')"
  [[ -n "$fingerprint" ]] || { echo 'FAIL: test GPG key has no fingerprint' >&2; exit 1; }
  GPG_KEY_ID="$fingerprint" "$scripts/sign_manifest.sh" sign \
    "$tmp/dist/SHA256SUMS" "$tmp/dist/SHA256SUMS.asc"
  EXPECTED_FPR="$fingerprint" "$scripts/sign_manifest.sh" verify \
    "$tmp/dist/SHA256SUMS" "$tmp/dist/SHA256SUMS.asc"
  if EXPECTED_FPR="0000000000000000000000000000000000000000" \
    "$scripts/sign_manifest.sh" verify "$tmp/dist/SHA256SUMS" "$tmp/dist/SHA256SUMS.asc" \
    >"$tmp/signature.out" 2>&1; then
    echo 'FAIL: sign_manifest accepted an untrusted fingerprint' >&2
    exit 1
  fi
fi

echo 'PYTYLIKI_ASM_GATE_SCRIPT_TESTS:PASS'
