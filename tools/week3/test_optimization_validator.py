"""Synthetic in-memory schema fixtures only; these are not timing evidence."""

import unittest

from validate_optimization import validate


def fixture():
    manifest = [dict(case_id="0", family="research", text_length="1000000",
                     pattern_length="32", alphabet="2", seed="1", text_checksum="2",
                     pattern_checksum="3", match_count="100", match_checksum="4")]
    raw = [dict(case_id="0", version=version, run_index=str(run), elapsed_ns=elapsed,
                batch="1", match_count="100", match_checksum="4")
           for version, elapsed in (("before", "100"), ("after", "90"))
           for run in range(9)]
    diagnostics = [dict(case_id="0", before_search_comparisons="1000100",
                        before_failure_transitions="10", after_search_comparisons="1000010",
                        after_failure_transitions="10")]
    return manifest, raw, diagnostics


class ValidatorTests(unittest.TestCase):
    def test_summary(self):
        summary = validate(*fixture(), count=1)
        self.assertEqual(summary[0]["status"], "faster")
        self.assertEqual(summary[0]["speedup"], "1.111111")

    def test_rejects_corruption(self):
        for mutation in ("missing", "duplicate", "negative", "mismatch", "diagnostic", "after"):
            manifest, raw, diagnostics = fixture()
            if mutation == "missing":
                raw.pop()
            elif mutation == "duplicate":
                raw.append(raw[0])
            elif mutation == "negative":
                raw[0]["elapsed_ns"] = "-1"
            elif mutation == "mismatch":
                raw[0]["match_checksum"] = "5"
            elif mutation == "diagnostic":
                diagnostics[0]["before_failure_transitions"] = "1000001"
            else:
                diagnostics[0]["after_search_comparisons"] = "1000000"
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                validate(manifest, raw, diagnostics, count=1)


if __name__ == "__main__":
    unittest.main()
