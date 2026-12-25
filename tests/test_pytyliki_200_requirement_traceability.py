#!/usr/bin/env python3
"""Guard the identity and traceability of all 200 language requirements."""

from __future__ import annotations

import pathlib
import re
import unittest


ROOT = pathlib.Path(__file__).resolve().parents[1]
LEDGER = ROOT / "docs" / "PYTYLIKI_200_REQUIREMENTS_TRACEABILITY_V1.md"
ROW = re.compile(
    r"^\|\s*(\d{3})\s*\|.*?\|\s*\x60PYT-REQ-(\d{3})\x60\s+[—-]",
    re.MULTILINE,
)


class RequirementTraceabilityTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.text = LEDGER.read_text(encoding="utf-8")
        cls.rows = ROW.findall(cls.text)

    def test_exactly_two_hundred_stable_requirement_ids(self) -> None:
        expected = [f"{number:03d}" for number in range(1, 201)]
        actual_ids = [requirement_id for requirement_id, _ in self.rows]
        self.assertEqual(actual_ids, expected)

    def test_each_requirement_has_its_matching_acceptance_gate(self) -> None:
        for requirement_id, gate_id in self.rows:
            with self.subTest(requirement=requirement_id):
                self.assertEqual(gate_id, requirement_id)

    def test_ledger_does_not_promote_unverified_work(self) -> None:
        for line in self.text.splitlines():
            if not re.match(r"^\|\s*\d{3}\s*\|", line):
                continue
            cells = [cell.strip() for cell in line.strip("|").split("|")]
            self.assertGreaterEqual(len(cells), 6, line)
            status = cells[3]
            self.assertFalse(status.startswith("IMPLEMENTED"), line)


if __name__ == "__main__":
    unittest.main(verbosity=2)
