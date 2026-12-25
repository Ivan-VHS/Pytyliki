#!/usr/bin/env bash
set -euo pipefail

MODE="${1:?usage: verify_hashes.sh <generate|check> <manifest-path> <artifacts...>}"
MANIFEST_INPUT="${2:?missing manifest path}"
shift 2

[[ "$#" -gt 0 ]] || {
    echo "FAIL: at least one artifact is required" >&2
    exit 1
}

REPO_ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd -P)"
cd "$REPO_ROOT"

fail() {
    printf 'FAIL: %s\n' "$1" >&2
    exit 1
}

normalize_repo_path() {
    local path="$1"
    local segment
    local -a segments

    [[ -n "$path" ]] || fail "empty path is not allowed"
    [[ "$path" != /* ]] || fail "paths must be relative to the repository root: $path"
    [[ "$path" != *$'\n'* ]] || fail "newlines in paths are not supported: $path"

    while [[ "$path" == ./* ]]; do
        path="${path#./}"
    done

    IFS='/' read -r -a segments <<<"$path"
    for segment in "${segments[@]}"; do
        [[ -n "$segment" && "$segment" != "." && "$segment" != ".." ]] \
            || fail "path is not normalized or escapes the repository: $path"
    done

    printf '%s\n' "$path"
}

MANIFEST="$(normalize_repo_path "$MANIFEST_INPUT")"

if command -v sha256sum >/dev/null 2>&1; then
    HASH_CMD=(sha256sum)
elif command -v shasum >/dev/null 2>&1; then
    HASH_CMD=(shasum -a 256)
else
    fail "no sha256sum or shasum found"
fi

tmp_dir="$(mktemp -d)"
trap 'rm -rf -- "$tmp_dir"' EXIT
raw_manifest="$tmp_dir/raw"
actual_manifest="$tmp_dir/actual"
expected_manifest="$tmp_dir/expected"
: >"$raw_manifest"

declare -a seen_paths=()
for artifact_input in "$@"; do
    artifact="$(normalize_repo_path "$artifact_input")"
    [[ "$artifact" != "$MANIFEST" ]] || fail "manifest cannot also be an input artifact: $artifact"
    for previous_path in "${seen_paths[@]}"; do
        [[ "$previous_path" != "$artifact" ]] || fail "duplicate artifact path: $artifact"
    done
    seen_paths+=("$artifact")

    [[ -f "$artifact" && ! -L "$artifact" ]] || fail "missing or symlinked artifact: $artifact"
    artifact_parent="$(cd -- "$(dirname -- "$artifact")" && pwd -P)" \
        || fail "artifact directory does not exist: $artifact"
    case "$artifact_parent/" in
        "$REPO_ROOT/"*) ;;
        *) fail "artifact resolves outside the repository: $artifact" ;;
    esac
    hash_output="$("${HASH_CMD[@]}" <"$artifact")" || fail "could not hash artifact: $artifact"
    digest="${hash_output%% *}"
    [[ "$digest" =~ ^[[:xdigit:]]{64}$ ]] || fail "unexpected SHA-256 output for: $artifact"
    printf '%s  %s\n' "$digest" "$artifact" >>"$raw_manifest"
done

LC_ALL=C sort -k2 "$raw_manifest" >"$actual_manifest"

case "$MODE" in
    generate)
        mkdir -p -- "$(dirname -- "$MANIFEST")"
        manifest_parent="$(cd -- "$(dirname -- "$MANIFEST")" && pwd -P)" \
            || fail "manifest directory cannot be created: $MANIFEST"
        case "$manifest_parent/" in
            "$REPO_ROOT/"*) ;;
            *) fail "manifest resolves outside the repository: $MANIFEST" ;;
        esac
        [[ ! -L "$MANIFEST" ]] || fail "manifest must not be a symlink: $MANIFEST"
        cp -- "$actual_manifest" "$MANIFEST"
        printf 'GENERATED: %s (%s entries)\n' "$MANIFEST" "$(wc -l <"$MANIFEST" | tr -d ' ')"
        ;;
    check)
        [[ -f "$MANIFEST" && ! -L "$MANIFEST" ]] || fail "manifest not found or symlinked: $MANIFEST"
        manifest_parent="$(cd -- "$(dirname -- "$MANIFEST")" && pwd -P)" \
            || fail "manifest directory does not exist: $MANIFEST"
        case "$manifest_parent/" in
            "$REPO_ROOT/"*) ;;
            *) fail "manifest resolves outside the repository: $MANIFEST" ;;
        esac
        LC_ALL=C sort -k2 "$MANIFEST" >"$expected_manifest"
        if diff -u "$expected_manifest" "$actual_manifest"; then
            printf 'PASS: artifact SHA-256 hashes match %s\n' "$MANIFEST"
        else
            fail "artifact hash mismatch against $MANIFEST"
        fi
        ;;
    *)
        fail "unknown mode '$MODE' (use generate or check)"
        ;;
esac
