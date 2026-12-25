#!/usr/bin/env python3
"""Regenerate the native C table from the JSON source catalogue."""
from __future__ import annotations
import argparse
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def c_string(value):
    if value is None:
        return "NULL"
    escaped = str(value).replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\r", "\\r")
    return '"' + escaped + '"'


def render(programs):
    rows = []
    for item in programs:
        fields = [c_string(item.get(key)) for key in
                  ("id", "name", "category", "description", "maturity", "handler", "dak_command")]
        rows.append("    { " + ", ".join(fields) + " },")
    return "\n".join(rows) + "\n"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    catalogue = json.loads((ROOT / "catalog.v1.json").read_text(encoding="utf-8"))
    programs = catalogue.get("programs")
    if not isinstance(programs, list) or len(programs) != 563:
        raise SystemExit("catalog.v1.json must contain exactly 563 programs")
    generated = render(programs)
    target = ROOT / "src" / "catalog_generated.inc"
    if args.check:
        if not target.exists() or target.read_text(encoding="utf-8") != generated:
            raise SystemExit("generated C table is stale; run generate_catalog.py")
        print("Generated C catalogue matches all 563 JSON records.")
        return 0
    target.write_text(generated, encoding="utf-8")
    print(f"Wrote {len(programs)} records to {target}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
