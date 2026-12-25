#!/usr/bin/env bash
set -euo pipefail

usage() {
  echo 'usage: sign_manifest.sh <sign|verify> <manifest-path> <signature-path>' >&2
}
MODE="${1:-}"
MANIFEST="${2:-}"
SIG_PATH="${3:-}"
if [[ -z "$MODE" || -z "$MANIFEST" || -z "$SIG_PATH" ]]; then usage; exit 2; fi
command -v gpg >/dev/null 2>&1 || { echo 'FAIL: gpg not found' >&2; exit 2; }

case "$MODE" in
  sign)
    [[ -f "$MANIFEST" ]] || { printf 'FAIL: manifest not found: %s\n' "$MANIFEST" >&2; exit 1; }
    [[ -n "${GPG_KEY_ID:-}" ]] || { echo 'FAIL: GPG_KEY_ID must identify the release signing key' >&2; exit 2; }
    mkdir -p -- "$(dirname -- "$SIG_PATH")"
    gpg_args=(--batch --yes --pinentry-mode loopback --local-user "$GPG_KEY_ID"
              --digest-algo SHA256 --armor --detach-sign --output "$SIG_PATH")
    if [[ -n "${GPG_PASSPHRASE:-}" ]]; then
      printf '%s' "$GPG_PASSPHRASE" | gpg "${gpg_args[@]}" --passphrase-fd 0 "$MANIFEST"
    else
      gpg "${gpg_args[@]}" "$MANIFEST"
    fi
    printf 'SIGNED: %s -> %s\n' "$MANIFEST" "$SIG_PATH"
    ;;
  verify)
    [[ -f "$MANIFEST" ]] || { printf 'FAIL: manifest not found: %s\n' "$MANIFEST" >&2; exit 1; }
    [[ -f "$SIG_PATH" ]] || { printf 'FAIL: signature not found: %s\n' "$SIG_PATH" >&2; exit 1; }
    status_file="$(mktemp)"
    error_file="$(mktemp)"
    trap 'rm -f -- "$status_file" "$error_file"' EXIT
    if ! gpg --batch --status-fd=1 --verify "$SIG_PATH" "$MANIFEST" >"$status_file" 2>"$error_file"; then
      echo "FAIL: cryptographic signature verification failed for $MANIFEST" >&2
      cat "$error_file" >&2
      cat "$status_file" >&2
      exit 1
    fi
    grep -q '^\[GNUPG:\] VALIDSIG ' "$status_file" || {
      echo 'FAIL: GPG did not report a valid signer fingerprint' >&2
      cat "$status_file" >&2
      exit 1
    }

    if [[ -n "${EXPECTED_FPR:-}" ]]; then
      expected="$(printf '%s' "$EXPECTED_FPR" | tr '[:lower:]' '[:upper:]' | tr -d '[:space:]')"
      signer="$(awk '/^\[GNUPG:\] VALIDSIG / { print toupper($3); exit }' "$status_file")"
      primary="$(awk '/^\[GNUPG:\] VALIDSIG / { print toupper(NF >= 12 ? $NF : $3); exit }' "$status_file")"
      if [[ "$expected" != "$signer" && "$expected" != "$primary" ]]; then
        printf 'FAIL: signer fingerprint mismatch (expected %s, signer %s, primary %s)\n' \
          "$expected" "${signer:-missing}" "${primary:-missing}" >&2
        exit 1
      fi
    else
      echo 'NOTICE: signature is cryptographically valid, but EXPECTED_FPR was not configured' >&2
    fi
    printf 'PASS: valid detached signature for %s\n' "$MANIFEST"
    ;;
  *) usage; exit 2 ;;
esac
