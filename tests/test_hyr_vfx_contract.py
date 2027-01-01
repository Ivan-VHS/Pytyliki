from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from check_hyr_vfx_contract import REQUIRED_FILES, validate_repo


GOOD_PARTICLES_H = """#define HYR_PARTICLE_MAX_CAPACITY 1024u
enum HyrParticleStatus { HYR_PARTICLE_OK = 0, HYR_PARTICLE_CAPACITY };
"""
GOOD_VFX_H = """#define HYR_VFX_MAX_EMITTERS 16u
#define HYR_VFX_MAX_EMIT_PER_TICK 128u
""" + "\n".join(f"void {name}(void);" for name in (
    "hyr_vfx_init", "hyr_vfx_emitter_create", "hyr_vfx_emitter_update",
    "hyr_vfx_emitter_set_enabled", "hyr_vfx_emitter_destroy",
    "hyr_vfx_emit_burst", "hyr_vfx_step", "hyr_vfx_build_draw_list",
    "hyr_vfx_set_callback", "hyr_vfx_provider_attach",
    "hyr_vfx_provider_enable", "hyr_vfx_provider_submit",
    "hyr_vfx_system_callback"
)) + "\nHYR_VFX_PROVIDER_FAILED\n"


class VfxContractCheckTests(unittest.TestCase):
    def make_fixture(self, root: Path, capacity: int = 1024) -> None:
        for relative in REQUIRED_FILES:
            target = root / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text("", encoding="utf-8")

        (root / REQUIRED_FILES[0]).write_text(
            GOOD_PARTICLES_H.replace("1024u", f"{capacity}u"), encoding="utf-8"
        )
        (root / REQUIRED_FILES[1]).write_text(GOOD_VFX_H, encoding="utf-8")
        (root / REQUIRED_FILES[3]).write_text(
            "provider->enabled != 0u; system->provider.enabled = 0u; "
            "HYR_VFX_PROVIDER_FAILED;", encoding="utf-8"
        )
        (root / REQUIRED_FILES[4]).write_text(
            "src/hyr_vfx.c test_hyr_vfx", encoding="utf-8"
        )
        (root / REQUIRED_FILES[5]).write_text(
            "engine/hyr/src/hyr_vfx.c test_hyr_vfx", encoding="utf-8"
        )

    def test_valid_contract_passes(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_fixture(root)
            report = validate_repo(root)
            self.assertTrue(report["passed"], report["issues"])
            self.assertEqual(report["limits"]["particle_capacity"], 1024)

    def test_mismatched_capacity_fails_closed(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_fixture(root, capacity=65536)
            report = validate_repo(root)
            self.assertFalse(report["passed"])
            self.assertTrue(any("capacity must be 1024" in issue for issue in report["issues"]))


if __name__ == "__main__":
    unittest.main()
