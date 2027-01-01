import hashlib
import json
import os
import tempfile
import unittest
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from validate_crown_four_bundle import BundleValidationError, validate_bundle


class CrownFourBundleTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.root = Path(self.temporary.name)
        (self.root / "assets").mkdir()
        self.asset = b"tiny deterministic pixel asset"
        (self.root / "assets" / "tiles.png").write_bytes(self.asset)
        self.manifest = self.root / "manifest.json"
        self.write_manifest()

    def tearDown(self):
        self.temporary.cleanup()

    def manifest_data(self):
        return {
            "schema": "pytyliki.crown-four-bundle.v1",
            "game_id": "crown-four",
            "version": "1.0.0",
            "board_size": 5,
            "player_move_limit": 4,
            "rules_abi": "dak.crown-four-rules/v1",
            "privacy": {
                "source_photographs_allowed": False,
                "personal_identifiers_allowed": False,
                "remote_runtime_required": False,
                "exif_metadata_allowed": False
            },
            "assets": [{
                "path": "assets/tiles.png",
                "sha256": hashlib.sha256(self.asset).hexdigest(),
                "bytes": len(self.asset)
            }]
        }

    def write_manifest(self, data=None):
        self.manifest.write_text(
            json.dumps(data if data is not None else self.manifest_data()),
            encoding="utf-8"
        )

    def test_valid_local_bundle(self):
        result = validate_bundle(self.root, Path("manifest.json"))
        self.assertEqual(result["status"], "valid")
        self.assertEqual(result["asset_count"], 1)
        self.assertEqual(result["total_bytes"], len(self.asset))

    def test_path_traversal_is_rejected(self):
        data = self.manifest_data()
        data["assets"][0]["path"] = "../tiles.png"
        self.write_manifest(data)
        with self.assertRaisesRegex(BundleValidationError, "traversal"):
            validate_bundle(self.root, Path("manifest.json"))

    def test_hash_mismatch_is_rejected(self):
        data = self.manifest_data()
        data["assets"][0]["sha256"] = "0" * 64
        self.write_manifest(data)
        with self.assertRaisesRegex(BundleValidationError, "SHA-256 mismatch"):
            validate_bundle(self.root, Path("manifest.json"))

    def test_photo_privacy_cannot_be_enabled(self):
        data = self.manifest_data()
        data["privacy"]["source_photographs_allowed"] = True
        self.write_manifest(data)
        with self.assertRaisesRegex(BundleValidationError, "flags must all be false"):
            validate_bundle(self.root, Path("manifest.json"))

    def test_wrong_move_limit_is_rejected(self):
        data = self.manifest_data()
        data["player_move_limit"] = 5
        self.write_manifest(data)
        with self.assertRaisesRegex(BundleValidationError, "exactly 4"):
            validate_bundle(self.root, Path("manifest.json"))

    def test_duplicate_paths_are_rejected(self):
        data = self.manifest_data()
        data["assets"].append(dict(data["assets"][0]))
        self.write_manifest(data)
        with self.assertRaisesRegex(BundleValidationError, "duplicate asset path"):
            validate_bundle(self.root, Path("manifest.json"))

    def test_symlink_assets_are_rejected(self):
        link = self.root / "assets" / "linked.png"
        try:
            link.symlink_to(self.root / "assets" / "tiles.png")
        except (OSError, NotImplementedError):
            self.skipTest("symlink creation is unavailable")
        data = self.manifest_data()
        data["assets"][0]["path"] = "assets/linked.png"
        self.write_manifest(data)
        with self.assertRaisesRegex(BundleValidationError, "symlink"):
            validate_bundle(self.root, Path("manifest.json"))


if __name__ == "__main__":
    unittest.main()
