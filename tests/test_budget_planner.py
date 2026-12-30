import unittest

from desktop.budget_planner import CAP, CATEGORIES, PRESETS, calculate_totals


class BudgetPlannerTests(unittest.TestCase):
    def test_balanced_preset_uses_full_cap(self):
        values = {row[0]: row[3] for row in CATEGORIES}
        totals = calculate_totals(values)
        self.assertEqual(totals["total"], CAP)
        self.assertEqual(totals["remaining"], 0)
        self.assertTrue(totals["within_budget"])

    def test_all_scenarios_have_six_categories_and_fit_cap(self):
        self.assertEqual(len(CATEGORIES), 6)
        for name, amounts in PRESETS.items():
            with self.subTest(name=name):
                values = {row[0]: amount for row, amount in zip(CATEGORIES, amounts, strict=True)}
                totals = calculate_totals(values)
                self.assertEqual(totals["total"], 500)
                self.assertTrue(totals["within_budget"])

    def test_overage_is_explicit_and_not_clamped(self):
        values = {row[0]: row[3] for row in CATEGORIES}
        values["groceries_core"] = 400
        totals = calculate_totals(values)
        self.assertEqual(totals["total"], 620)
        self.assertEqual(totals["overage"], 120)
        self.assertFalse(totals["within_budget"])

    def test_missing_or_extra_categories_are_rejected(self):
        with self.assertRaises(ValueError):
            calculate_totals({"groceries_core": 100})
        values = {row[0]: row[3] for row in CATEGORIES}
        values["unexpected"] = 0
        with self.assertRaises(ValueError):
            calculate_totals(values)

    def test_invalid_increments_and_negative_amounts_are_rejected(self):
        values = {row[0]: row[3] for row in CATEGORIES}
        values["groceries_core"] = 111
        with self.assertRaises(ValueError):
            calculate_totals(values)
        values["groceries_core"] = -10
        with self.assertRaises(ValueError):
            calculate_totals(values)

    def test_invalid_cap_is_rejected(self):
        values = {row[0]: row[3] for row in CATEGORIES}
        for cap in (-1, True, 1.5):
            with self.subTest(cap=cap), self.assertRaises(ValueError):
                calculate_totals(values, cap)


if __name__ == "__main__":
    unittest.main()
