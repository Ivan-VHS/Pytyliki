#!/usr/bin/env bash
set -euo pipefail

usage() {
  echo 'usage: verify_hashes.sh generate <manifest> <file>... | check <manifest>' >&2
}

MODE="${1:-}"
MANIFEST="${2:-}"
if [[ -z "$MODE" || -z "$MANIFEST" ]]; then usage; exit 2; fi
command -v sha256sum >/dev/null 2>&1 || { echo 'FAIL: sha256sum not found' >&2; exit 2; }

manifest_parent="$(dirname -- "$MANIFEST")"
manifest_name="$(basename -- "$MANIFEST")"
[[ -d "$manifest_parent" ]] || { printf 'FAIL: manifest directory not found: %s\n' "$manifest_parent" >&2; exit 1; }
manifest_dir="$(cd "$manifest_parent" && pwd -P)"

case "$MODE" in
  generate)
    shift 2
    (($# > 0)) || { usage; exit 2; }
    names=()
    seen='|'
    for input in "$@"; do
      [[ -f "$input" ]] || { printf 'FAIL: artifact not found: %s\n' "$input" >&2; exit 1; }
      input_parent="$(cd "$(dirname -- "$input")" && pwd -P)"
      [[ "$input_parent" == "$manifest_dir" ]] || {
        printf 'FAIL: artifact must be alongside manifest: %s\n' "$input" >&2
        exit 1
      }
      name="$(basename -- "$input")"
      case "$name" in
        [A-Za-z0-9_]* ) ;;
        * ) printf 'FAIL: artifact name must start with an alphanumeric or underscore: %s\n' "$name" >&2; exit 1 ;;
      esac
      case "$name" in
        *[!A-Za-z0-9._-]*) printf 'FAIL: unsupported artifact name: %s\n' "$name" >&2; exit 1 ;;
      esac
      [[ "$seen" != *"|$name|"* ]] || { printf 'FAIL: duplicate artifact: %s\n' "$name" >&2; exit 1; }
      seen+="$name|"
      names+=("$name")
    done
    tmp_manifest="$(mktemp "$manifest_dir/.${manifest_name}.tmp.XXXXXX")"
    trap 'rm -f -- "$tmp_manifest"' EXIT
    (cd "$manifest_dir" && LC_ALL=C sha256sum -- "${names[@]}") > "$tmp_manifest"
    mv -f -- "$tmp_manifest" "$manifest_dir/$manifest_name"
    trap - EXIT
    printf 'GENERATED: %s (%s files)\n' "$MANIFEST" "${#names[@]}"
    ;;
  check)
    [[ -f "$MANIFEST" ]] || { printf 'FAIL: manifest not found: %s\n' "$MANIFEST" >&2; exit 1; }
    [[ -s "$MANIFEST" ]] || { printf 'FAIL: manifest is empty: %s\n' "$MANIFEST" >&2; exit 1; }
    while IFS= read -r line || [[ -n "$line" ]]; do
      [[ "$line" =~ ^[[:xdigit:]]{64}\ \ ([A-Za-z0-9._-]+)$ ]] || {
        printf 'FAIL: malformed or unsafe manifest entry: %s\n' "$line" >&2
        exit 1
      }
      [[ -f "$manifest_dir/${BASH_REMATCH[1]}" ]] || {
        printf 'FAIL: manifest artifact is missing or outside its directory: %s\n' "${BASH_REMATCH[1]}" >&2
        exit 1
      }
    done < "$MANIFEST"
    (cd "$manifest_dir" && sha256sum --check --strict "$manifest_name")
    ;;
  *) usage; exit 2 ;;
esac
