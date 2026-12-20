import unittest

from tools.validate_legacy_utility_catalog import load_catalog


class LegacyUtilityCatalogTests(unittest.TestCase):
    def test_catalogue_has_unique_stable_ids(self):
        catalog = load_catalog()
        ids = [item["id"] for item in catalog["tools"]]
        self.assertEqual(len(ids), len(set(ids)))
        self.assertGreaterEqual(len(ids), 80)

    def test_recovered_items_are_not_misreported_as_implemented(self):
        catalog = load_catalog()
        for item in catalog["tools"]:
            self.assertEqual(item["status"], "historical_candidate")
            self.assertEqual(item["implementation_status"], "not_verified")
            self.assertEqual(
                item["default_policy"],
                "no_execution_until_specified_and_reviewed",
            )

    def test_every_item_uses_a_declared_family(self):
        catalog = load_catalog()
        family_ids = {item["id"] for item in catalog["families"]}
        self.assertTrue(all(item["family"] in family_ids for item in catalog["tools"]))


if __name__ == "__main__":
    unittest.main()
