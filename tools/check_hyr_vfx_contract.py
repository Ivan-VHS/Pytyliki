#!/usr/bin/env python3
"""Read-only consistency checker for a HopeYouRise VFX source checkout.

The checker reads a known set of source/manifest files. It never imports,
executes, rewrites or loads engine code.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any

REQUIRED_FILES = (
    "engine/hyr/include/hyr/hyr_particles.h",
    "engine/hyr/include/hyr/hyr_vfx.h",
    "engine/hyr/src/hyr_particles.c",
    "engine/hyr/src/hyr_vfx.c",
    "engine/hyr/CMakeLists.txt",
    "build.zig",
)

REQUIRED_VFX_SYMBOLS = (
    "hyr_vfx_init",
    "hyr_vfx_emitter_create",
    "hyr_vfx_emitter_update",
    "hyr_vfx_emitter_set_enabled",
    "hyr_vfx_emitter_destroy",
    "hyr_vfx_emit_burst",
    "hyr_vfx_step",
    "hyr_vfx_build_draw_list",
    "hyr_vfx_set_callback",
    "hyr_vfx_provider_attach",
    "hyr_vfx_provider_enable",
    "hyr_vfx_provider_submit",
    "hyr_vfx_system_callback",
)


def _read(root: Path, relative: str, issues: list[str]) -> str:
    path = root / relative
    try:
        return path.read_text(encoding="utf-8")
    except OSError as exc:
        issues.append(f"missing/unreadable {relative}: {exc}")
        return ""


def _macro_value(source: str, name: str) -> int | None:
    match = re.search(rf"^\s*#define\s+{re.escape(name)}\s+(\d+)u?\s*$", source, re.MULTILINE)
    return int(match.group(1)) if match else None


def validate_repo(root: Path) -> dict[str, Any]:
    issues: list[str] = []
    files = {relative: _read(root, relative, issues) for relative in REQUIRED_FILES}
    particle_header = files[REQUIRED_FILES[0]]
    vfx_header = files[REQUIRED_FILES[1]]
    particle_source = files[REQUIRED_FILES[2]]
    vfx_source = files[REQUIRED_FILES[3]]
    cmake = files[REQUIRED_FILES[4]]
    zig = files[REQUIRED_FILES[5]]

    capacity = _macro_value(particle_header, "HYR_PARTICLE_MAX_CAPACITY")
    emitters = _macro_value(vfx_header, "HYR_VFX_MAX_EMITTERS")
    per_tick = _macro_value(vfx_header, "HYR_VFX_MAX_EMIT_PER_TICK")

    if capacity != 1024:
        issues.append(f"native particle capacity must be 1024, found {capacity!r}")
    if emitters != 16:
        issues.append(f"VFX emitter slot limit must be 16, found {emitters!r}")
    if per_tick != 128:
        issues.append(f"per-emitter emission cap must be 128, found {per_tick!r}")

    if "HYR_PARTICLE_CAPACITY" not in particle_header:
        issues.append("particle-pool-full status HYR_PARTICLE_CAPACITY is missing")
    if re.search(r"^\s*#define\s+HYR_PARTICLE_CAPACITY\b", particle_header, re.MULTILINE):
        issues.append("HYR_PARTICLE_CAPACITY must remain an enum status, not a size macro")

    for symbol in REQUIRED_VFX_SYMBOLS:
        if symbol not in vfx_header:
            issues.append(f"public VFX API is missing {symbol}")

    if "provider->enabled != 0u" not in vfx_source:
        issues.append("provider attach must reject an already-enabled descriptor")
    if "system->provider.enabled = 0u" not in vfx_source:
        issues.append("provider attach must persist a disabled-by-default state")
    if "HYR_VFX_PROVIDER_FAILED" not in vfx_source or "HYR_VFX_PROVIDER_FAILED" not in vfx_header:
        issues.append("provider submission failure must have a typed status")
    if "src/hyr_vfx.c" not in cmake or "test_hyr_vfx" not in cmake:
        issues.append("CMake must build the VFX source and its native regression test")
    if "engine/hyr/src/hyr_vfx.c" not in zig or "test_hyr_vfx" not in zig:
        issues.append("Zig build must include the VFX source and regression test")

    return {
        "schema": "pytyliki.hyr-vfx-contract-report.v1",
        "repository": str(root.resolve()),
        "passed": not issues,
        "limits": {
            "particle_capacity": capacity,
            "emitter_slots": emitters,
            "per_emitter_per_tick": per_tick,
        },
        "files_checked": len(REQUIRED_FILES),
        "issues": issues,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo-root", type=Path, required=True, help="HopeYouRise checkout to inspect")
    parser.add_argument("--json", action="store_true", help="Print a machine-readable JSON report")
    args = parser.parse_args()

    report = validate_repo(args.repo_root)
    if args.json:
        print(json.dumps(report, indent=2))
    elif report["passed"]:
        print("HYR VFX contract: PASS")
        print(f"limits: {report['limits']}")
    else:
        print("HYR VFX contract: FAIL")
        for issue in report["issues"]:
            print(f"- {issue}")
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
