#!/usr/bin/env python3
"""Read-only validation for the 205 KiB SVG floor and XML validity."""
from __future__ import annotations
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
MIN_BYTES = 205 * 1024
def main() -> int:
    result = subprocess.run(["git", "ls-files", "-z"], cwd=ROOT, check=True, stdout=subprocess.PIPE)
    files = [ROOT / item.decode("utf-8") for item in result.stdout.split(b"\\0") if item and Path(item.decode("utf-8")).suffix.lower() == ".svg"]
    errors = []
    for path in files:
        try:
            if path.stat().st_size < MIN_BYTES:
                errors.append(f"{path.relative_to(ROOT)}: {path.stat().st_size} bytes (minimum {MIN_BYTES})")
            root = ET.parse(path).getroot()
            if root.tag.rsplit("}", 1)[-1].lower() != "svg":
                errors.append(f"{path.relative_to(ROOT)}: root element is not <svg>")
        except (OSError, ET.ParseError) as exc:
            errors.append(f"{path.relative_to(ROOT)}: {exc}")
    if errors:
        print("\\n".join(errors), file=sys.stderr)
        return 1
    print(f"SVG size floor passed: {len(files)} files; minimum {MIN_BYTES} bytes each.")
    return 0
if __name__ == "__main__":
    raise SystemExit(main())
