#!/usr/bin/env python3
"""Validate a local CROWN//FOUR content bundle before packaging."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import stat
import sys
from pathlib import Path, PurePosixPath
from typing import Any

SCHEMA = "pytyliki.crown-four-bundle.v1"
GAME_ID = "crown-four"
ALLOWED_EXTENSIONS = {".json", ".png", ".wav", ".txt"}
MAX_ASSET_BYTES = 2 * 1024 * 1024
MAX_TOTAL_BYTES = 16 * 1024 * 1024
MAX_ASSETS = 64


class BundleValidationError(ValueError):
    """A bundle is unsafe, malformed or does not match its content hashes."""


def _require(condition: bool, message: str) -> None:
    if not condition:
        raise BundleValidationError(message)


def _safe_relative_path(value: Any) -> PurePosixPath:
    _require(isinstance(value, str) and value, "asset path must be a non-empty string")
    _require("\\" not in value and ":" not in value, f"unsafe path syntax: {value!r}")
    path = PurePosixPath(value)
    _require(not path.is_absolute(), f"absolute asset path is forbidden: {value}")
    _require(all(part not in ("", ".", "..") for part in path.parts),
             f"dot or traversal component is forbidden: {value}")
    _require(path.suffix.lower() in ALLOWED_EXTENSIONS,
             f"asset extension is not allowed: {path.suffix}")
    return path


def _sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(64 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def validate_bundle(package_root: Path, manifest_path: Path) -> dict[str, Any]:
    root = package_root.resolve(strict=True)
    _require(root.is_dir(), "package root must be a directory")
    _require(not manifest_path.is_symlink(), "manifest symlinks are forbidden")
    manifest_file = manifest_path if manifest_path.is_absolute() else root / manifest_path
    _require(manifest_file.is_file(), f"manifest not found: {manifest_file}")
    try:
        manifest_file.resolve(strict=True).relative_to(root)
    except (ValueError, FileNotFoundError) as exc:
        raise BundleValidationError("manifest must be inside the package root") from exc

    try:
        manifest = json.loads(manifest_file.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as exc:
        raise BundleValidationError(f"manifest cannot be read as UTF-8 JSON: {exc}") from exc

    _require(isinstance(manifest, dict), "manifest root must be an object")
    required = {
        "schema", "game_id", "version", "board_size",
        "player_move_limit", "rules_abi", "privacy", "assets",
    }
    _require(set(manifest) == required, "manifest fields do not match the v1 contract")
    _require(manifest["schema"] == SCHEMA, "unsupported bundle schema")
    _require(manifest["game_id"] == GAME_ID, "unexpected game id")
    _require(isinstance(manifest["version"], str) and manifest["version"].strip(),
             "version must be a non-empty string")
    _require(manifest["board_size"] == 5, "CROWN//FOUR board size must be 5")
    _require(manifest["player_move_limit"] == 4, "player move limit must be exactly 4")
    _require(manifest["rules_abi"] == "dak.crown-four-rules/v1",
             "unsupported DAK rules ABI")

    privacy = manifest["privacy"]
    _require(isinstance(privacy, dict), "privacy policy must be an object")
    _require(set(privacy) == {
        "source_photographs_allowed",
        "personal_identifiers_allowed",
        "remote_runtime_required",
        "exif_metadata_allowed",
    }, "privacy fields do not match the v1 contract")
    _require(all(value is False for value in privacy.values()),
             "personal/source-photo/EXIF/remote runtime flags must all be false")

    assets = manifest["assets"]
    _require(isinstance(assets, list) and 1 <= len(assets) <= MAX_ASSETS,
             f"assets must contain 1..{MAX_ASSETS} entries")
    seen: set[str] = set()
    total_bytes = 0

    for index, asset in enumerate(assets):
        _require(isinstance(asset, dict), f"asset {index} must be an object")
        _require(set(asset) == {"path", "sha256", "bytes"},
                 f"asset {index} fields do not match the v1 contract")
        relative = _safe_relative_path(asset["path"])
        normalized = relative.as_posix()
        _require(normalized not in seen, f"duplicate asset path: {normalized}")
        seen.add(normalized)

        digest = asset["sha256"]
        _require(isinstance(digest, str) and len(digest) == 64
                 and all(char in "0123456789abcdef" for char in digest),
                 f"asset {normalized} has an invalid lowercase SHA-256")

        declared_bytes = asset["bytes"]
        _require(isinstance(declared_bytes, int) and not isinstance(declared_bytes, bool)
                 and 0 <= declared_bytes <= MAX_ASSET_BYTES,
                 f"asset {normalized} exceeds the per-file size budget")

        candidate = root.joinpath(*relative.parts)
        current = root
        for part in relative.parts:
            current = current / part
            _require(not current.is_symlink(), f"symlink asset path is forbidden: {normalized}")
        try:
            resolved = candidate.resolve(strict=True)
            resolved.relative_to(root)
        except (ValueError, FileNotFoundError) as exc:
            raise BundleValidationError(f"asset escapes the package or is missing: {normalized}") from exc

        _require(resolved.is_file(), f"asset is not a regular file: {normalized}")
        mode = resolved.stat().st_mode
        _require(not (mode & (stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)),
                 f"executable assets are forbidden: {normalized}")
        actual_bytes = resolved.stat().st_size
        _require(actual_bytes == declared_bytes,
                 f"byte count mismatch for {normalized}: declared {declared_bytes}, got {actual_bytes}")
        actual_hash = _sha256(resolved)
        _require(actual_hash == digest, f"SHA-256 mismatch for {normalized}")

        total_bytes += actual_bytes
        _require(total_bytes <= MAX_TOTAL_BYTES, "bundle exceeds the total size budget")

    return {
        "game_id": GAME_ID,
        "asset_count": len(assets),
        "total_bytes": total_bytes,
        "status": "valid",
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("package_root", type=Path, help="root directory of the local bundle")
    parser.add_argument("--manifest", type=Path, default=Path("manifest.json"),
                        help="manifest path relative to package root (default: manifest.json)")
    args = parser.parse_args(argv)
    try:
        result = validate_bundle(args.package_root, args.manifest)
    except (BundleValidationError, OSError) as exc:
        print(f"CROWN//FOUR bundle rejected: {exc}", file=sys.stderr)
        return 2
    print(json.dumps(result, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
