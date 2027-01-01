#!/usr/bin/env python3
"""Read-only DAKEXE v1 inspector for Pytyliki."""
from __future__ import annotations
import argparse, hashlib, json, struct, sys
from pathlib import Path

MAGIC = b"DAKEXE\r\n"
WASM = b"\x00asm\x01\x00\x00\x00"
HEADER = 96
MAX_MANIFEST = 1_048_576
MAX_PAYLOAD = 536_870_912

def inspect(path: Path) -> dict:
    size = path.stat().st_size
    if size < HEADER:
        raise ValueError("truncated DAK header")
    if size > HEADER + MAX_MANIFEST + 7 + MAX_PAYLOAD:
        raise ValueError("DAK file exceeds v1 size limits")
    data = path.read_bytes()
    if data[:8] != MAGIC:
        raise ValueError("invalid DAKEXE signature")
    major, minor = struct.unpack_from("<HH", data, 8)
    header_size, flags, kind, manifest_format, reserved = struct.unpack_from("<IIIII", data, 12)
    manifest_offset, manifest_size, payload_offset, payload_size = struct.unpack_from("<QQQQ", data, 32)
    digest = data[64:96]
    if (major, minor) != (1, 0) or header_size != HEADER or flags or kind != 1 or manifest_format != 1 or reserved:
        raise ValueError("unsupported or invalid DAK header")
    if manifest_offset != HEADER or not 0 < manifest_size <= MAX_MANIFEST or not 8 <= payload_size <= MAX_PAYLOAD:
        raise ValueError("invalid DAK section sizes")
    end_manifest = manifest_offset + manifest_size
    if end_manifest > (1 << 64) - 1 - 7:
        raise ValueError("manifest offset overflow")
    expected_payload = (end_manifest + 7) & ~7
    end_payload = payload_offset + payload_size
    if payload_offset != expected_payload or end_payload != len(data) or end_payload > (1 << 64) - 1:
        raise ValueError("invalid DAK section offsets")
    if any(data[end_manifest:payload_offset]):
        raise ValueError("non-zero DAK alignment padding")
    manifest = json.loads(data[manifest_offset:end_manifest].decode("utf-8"))
    if not isinstance(manifest, dict) or manifest.get("schema") != "dak.manifest.v1":
        raise ValueError("invalid DAK manifest schema")
    if manifest.get("target") != "wasm32-wasip1" or manifest.get("abi") != "dak-wasi-v1":
        raise ValueError("unsupported DAK ABI")
    payload = data[payload_offset:end_payload]
    if payload[:8] != WASM:
        raise ValueError("payload is not WebAssembly 1.0")
    actual = hashlib.sha256(payload).digest()
    if actual != digest:
        raise ValueError("DAK payload SHA-256 mismatch")
    return {"format_version": "1.0", "manifest_size": manifest_size, "payload_size": payload_size,
            "payload_sha256": actual.hex(), "verification_status": "verified", "execution_performed": False}

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path)
    args = parser.parse_args()
    try:
        print(json.dumps(inspect(args.file), indent=2, sort_keys=True))
        return 0
    except (OSError, ValueError, UnicodeError, json.JSONDecodeError) as exc:
        print(f"pytyliki dak-inspect: {exc}", file=sys.stderr)
        return 1

if __name__ == "__main__":
    raise SystemExit(main())
