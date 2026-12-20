import unittest

from tools.validate_workbench_capabilities import load_catalog


class WorkbenchCapabilityTests(unittest.TestCase):
    def test_catalogue_contains_ninety_six_stable_capabilities(self):
        catalog = load_catalog()
        ids = [item["id"] for item in catalog["capabilities"]]
        self.assertEqual(len(ids), 96)
        self.assertEqual(len(ids), len(set(ids)))

    def test_old_product_labels_are_not_active_catalogue_entries(self):
        catalog = load_catalog()
        ids = {item["id"] for item in catalog["capabilities"]}
        names = {item["name"] for item in catalog["capabilities"]}
        self.assertNotIn("hex-diff", ids)
        self.assertNotIn("ToolNG", names)
        self.assertNotIn("Kloz", names)

    def test_file_comparison_is_embedded_in_workbench(self):
        catalog = load_catalog()
        item = next(x for x in catalog["capabilities"] if x["id"] == "file-content-comparison")
        self.assertEqual(item["suite"], "file-integrity")
        self.assertEqual(item["owner"], "Ivan-VHS/Pytyliki")
        self.assertEqual(item["maturity"], "partial")
        self.assertTrue(item["enabled"])

    def test_unimplemented_capabilities_are_not_executable(self):
        catalog = load_catalog()
        for item in catalog["capabilities"]:
            if item["maturity"] == "planned":
                self.assertFalse(item["enabled"])
                self.assertEqual(item["implementation_status"], "not_implemented")


if __name__ == "__main__":
    unittest.main()
