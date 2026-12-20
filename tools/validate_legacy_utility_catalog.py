#!/usr/bin/env python3
"""Validate the recovered Pytyliki legacy utility catalogue.

This checks inventory integrity only. It does not probe hardware or execute tools.
"""
from __future__ import annotations

import json
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
CATALOG_PATH = ROOT / "catalogs" / "legacy-utility-candidates.v1.json"
VALID_STATUSES = {"historical_candidate", "accepted", "implemented", "deprecated"}
VALID_IMPLEMENTATION = {"not_verified", "partial", "implemented", "deprecated"}


def load_catalog(path: Path = CATALOG_PATH) -> dict[str, Any]:
    try:
        payload = json.loads(path.read_text(encoding="utf-8"))
    except OSError as exc:
        raise ValueError(f"cannot read catalogue: {exc}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON at line {exc.lineno}: {exc.msg}") from exc

    if not isinstance(payload, dict):
        raise ValueError("catalogue root must be an object")
    if payload.get("schema") != "pytyliki.legacy-utility-catalog.v1":
        raise ValueError("unexpected schema identifier")
    if payload.get("version") != 1:
        raise ValueError("unsupported catalogue version")

    families = payload.get("families")
    tools = payload.get("tools")
    if not isinstance(families, list) or not isinstance(tools, list):
        raise ValueError("families and tools must be arrays")

    family_ids = {
        item.get("id") for item in families
        if isinstance(item, dict) and isinstance(item.get("id"), str)
    }
    ids: set[str] = set()
    for item in tools:
        if not isinstance(item, dict):
            raise ValueError("each tool entry must be an object")
        tool_id = item.get("id")
        if not isinstance(tool_id, str) or not tool_id:
            raise ValueError("tool id must be a non-empty string")
        if tool_id in ids:
            raise ValueError(f"duplicate tool id: {tool_id}")
        ids.add(tool_id)
        if item.get("family") not in family_ids:
            raise ValueError(f"{tool_id}: unknown family")
        if item.get("status") not in VALID_STATUSES:
            raise ValueError(f"{tool_id}: invalid status")
        if item.get("implementation_status") not in VALID_IMPLEMENTATION:
            raise ValueError(f"{tool_id}: invalid implementation status")
        if not isinstance(item.get("summary"), str) or not item["summary"].strip():
            raise ValueError(f"{tool_id}: missing summary")

    return payload


def main() -> int:
    catalog = load_catalog()
    print(f"OK: {len(catalog['tools'])} historical utility candidates")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
