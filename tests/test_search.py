"""Black-box checks using independently constructed text examples."""

from pathlib import Path
import re
import subprocess
import sys
import unittest

BINARY = Path(sys.argv.pop(1)).resolve() if len(sys.argv) > 1 else None
MATCH = re.compile(r"line\s+(\d+):\n-> ([^\n]*)\n-> score =\s*(\d+)\n")


def ranked_results(output):
    if "Stage 3\n-------\n" not in output:
        return []
    ranking = output.split("Stage 3\n-------\n", 1)[1]
    return [(int(index), text, int(score)) for index, text, score in MATCH.findall(ranking)]


class SearchChecks(unittest.TestCase):
    def run_search(self, text, *terms):
        result = subprocess.run(
            [str(BINARY), *terms], input=text, text=True,
            capture_output=True, timeout=10,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stderr, "", result.stderr)
        return result.stdout

    def test_empty_input(self):
        out = self.run_search("", "search")
        self.assertEqual(ranked_results(out), [])
        self.assertNotIn("Stage 1", out)

    def test_exact_match(self):
        out = self.run_search("search\n", "search")
        self.assertEqual(ranked_results(out), [(0, "search", 63)])

    def test_case_insensitive_match(self):
        out = self.run_search("SeArCh\n", "SEARCH")
        self.assertEqual(ranked_results(out), [(0, "SeArCh", 63)])

    def test_partial_prefix(self):
        out = self.run_search("seam\n", "search")
        self.assertEqual(ranked_results(out), [(0, "seam", 7)])

    def test_match_inside_a_line(self):
        out = self.run_search("xxsearchxx\n", "search")
        self.assertEqual(ranked_results(out), [(0, "xxsearchxx", 63)])

    def test_overlapping_terms_use_the_strongest_match(self):
        out = self.run_search("search\n", "se", "search")
        self.assertEqual(ranked_results(out), [(0, "search", 63)])

    def test_repeated_occurrences_contribute(self):
        out = self.run_search("search search\n", "search")
        self.assertEqual(ranked_results(out), [(0, "search search", 126)])

    def test_duplicate_query_terms_do_not_inflate_scores(self):
        out = self.run_search("search\n", "search", "search")
        self.assertEqual(ranked_results(out), [(0, "search", 63)])

    def test_match_length_is_capped_at_ten(self):
        out = self.run_search("abcdefghijklmn\n", "abcdefghijklmn")
        self.assertEqual(ranked_results(out), [(0, "abcdefghijklmn", 1023)])

    def test_equal_scores_keep_input_order(self):
        lines = ["sea oak", "sea elm", "sea yew"]
        out = self.run_search("\n".join(lines) + "\n", "search")
        self.assertEqual(ranked_results(out), [(i, line, 7) for i, line in enumerate(lines)])

    def test_no_query_terms(self):
        out = self.run_search("alpha\nbeta\ngamma\n")
        self.assertEqual(ranked_results(out), [(0, "alpha", 0), (1, "beta", 0), (2, "gamma", 0)])

    def test_top_five_are_sorted_by_score(self):
        lines = ["s", "se", "sea", "sear", "searc", "search"]
        out = self.run_search("\n".join(lines) + "\n", "search")
        self.assertEqual(ranked_results(out), [(5, "search", 63), (4, "searc", 31),
                         (3, "sear", 15), (2, "sea", 7), (1, "se", 3)])

    def test_missing_final_newline(self):
        out = self.run_search("search", "search")
        self.assertEqual(ranked_results(out), [(0, "search", 63)])

    def test_long_line_is_truncated_without_leaking_into_next_line(self):
        out = self.run_search("x" * 80 + "search\nsearch\n", "search")
        self.assertEqual(ranked_results(out), [(1, "search", 63), (0, "x" * 80, 0)])
        self.assertRegex(out, r"-> length =\s*80\n")

    def test_input_limit_is_999_lines(self):
        out = self.run_search("zz\n" * 999 + "search\n", "search")
        self.assertIn("line 998:", out)
        self.assertEqual(ranked_results(out), [(i, "zz", 0) for i in range(5)])

    def test_blank_lines_are_retained(self):
        out = self.run_search("\n\n", "search")
        self.assertEqual(ranked_results(out), [(0, "", 0), (1, "", 0)])
        self.assertIn("average line = 0.00 characters", out)

    def test_literal_ascii_punctuation(self):
        out = self.run_search("dev-1\n", "dev-1")
        self.assertEqual(ranked_results(out), [(0, "dev-1", 31)])

    def test_query_order_does_not_change_results(self):
        text = "search data\ndata notes\nsearch report\n"
        self.assertEqual(self.run_search(text, "search", "data"),
                         self.run_search(text, "data", "search"))


if __name__ == "__main__":
    if BINARY is None or not BINARY.is_file():
        raise SystemExit("Usage: python3 tests/test_search.py path/to/text-search")
    unittest.main(verbosity=2)
