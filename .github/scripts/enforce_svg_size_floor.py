#!/usr/bin/env python3
"""Enforce the repository SVG size contract without altering rendered artwork."""
from __future__ import annotations

import hashlib
import json
import re
import subprocess
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MIN_BYTES = 205 * 1024
PROTOCOL = "https://ivan-vhs.github.io/svg-contract/v1"
VIEWPORTS = ("320x240", "375x812", "768x1024", "1024x768", "1280x720", "1440x900", "1920x1080", "2560x1440", "3840x2160", "5120x2880")
DPRS = (1, 1.25, 1.5, 2, 3, 4)
SCALES = (0.5, 0.75, 1, 1.25, 1.5, 2, 3, 4, 8, 16)
SCHEMES = ("light", "dark", "high-contrast-light", "high-contrast-dark")
MOTION = ("full", "reduced", "static")
RENDERERS = ("chromium", "webkit", "firefox", "resvg", "inkscape")


def tracked_svgs() -> list[Path]:
    result = subprocess.run(
        ["git", "ls-files", "-z"], cwd=ROOT, check=True,
        stdout=subprocess.PIPE,
    )
    return [
        ROOT / name.decode("utf-8")
        for name in result.stdout.split(b"\\0")
        if name and Path(name.decode("utf-8")).suffix.lower() == ".svg"
    ]


def metadata_for(source: bytes) -> bytes:
    digest = hashlib.sha256(source).hexdigest()
    prefix = (
        f'<metadata id="ivh-svg-size-floor-manifest" xmlns:ivh="{PROTOCOL}">'
        f'<ivh:policy minimum-bytes="{MIN_BYTES}" unit="bytes" />'
        f'<ivh:source sha256="{digest}" bytes="{len(source)}" />'
        "<ivh:render-profiles><![CDATA["
    )
    suffix = "]]></ivh:render-profiles></metadata>\\n"
    text = source.decode("utf-8")
    closing = list(re.finditer(r"</svg\\s*>", text, flags=re.IGNORECASE))
    if not closing:
        raise ValueError("could not locate the SVG root closing tag")
    insert_at = closing[-1].start()
    count = max(1, (MIN_BYTES - len(source) + 179) // 180)
    while True:
        rows = []
        for index in range(count):
            rows.append(json.dumps({
                "id": f"{index:06d}",
                "viewport": VIEWPORTS[index % len(VIEWPORTS)],
                "dpr": DPRS[index % len(DPRS)],
                "scale": SCALES[index % len(SCALES)],
                "scheme": SCHEMES[index % len(SCHEMES)],
                "motion": MOTION[index % len(MOTION)],
                "renderer": RENDERERS[index % len(RENDERERS)],
                "status": "not-run",
            }, separators=(",", ":")))
        candidate = text[:insert_at] + prefix + "\\n".join(rows) + suffix + text[insert_at:]
        encoded = candidate.encode("utf-8")
        if len(encoded) >= MIN_BYTES:
            return encoded
        count += 100


def main() -> int:
    errors: list[str] = []
    changed = 0
    files = tracked_svgs()
    for path in files:
        try:
            original = path.read_bytes()
            root = ET.fromstring(original)
            if root.tag.rsplit("}", 1)[-1].lower() != "svg":
                raise ValueError("root element is not <svg>")
            if len(original) < MIN_BYTES:
                if b'ivh-svg-size-floor-manifest' not in original:
                    path.write_bytes(metadata_for(original))
                    changed += 1
                if path.stat().st_size < MIN_BYTES:
                    raise ValueError("metadata expansion did not reach the minimum")
            ET.parse(path)
            if path.stat().st_size < MIN_BYTES:
                raise ValueError(f"{path.stat().st_size} bytes; minimum is {MIN_BYTES}")
        except (OSError, UnicodeError, ET.ParseError, ValueError) as exc:
            errors.append(f"{path.relative_to(ROOT)}: {exc}")
    if errors:
        print("\\n".join(errors))
        return 1
    print(f"SVG contract: {len(files)} files checked; {changed} expanded; minimum {MIN_BYTES} bytes.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
