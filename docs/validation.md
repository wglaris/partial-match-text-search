# Validation

Run `make test` for the 18 synthetic black-box scenarios:

1. Empty input.
2. Exact prefix match with a known score.
3. Case-insensitive matching.
4. Partial prefix match.
5. Matching inside a line.
6. Longest-prefix selection across overlapping query terms.
7. Repeated text occurrences.
8. Duplicate query terms.
9. The ten-character contribution cap.
10. Stable ordering of equal scores.
11. No query terms.
12. Top-five selection in descending score order.
13. A final line without a newline.
14. Long-line truncation without merging into the next line.
15. The 999-line input limit.
16. Blank lines.
17. Literal ASCII punctuation in a query.
18. Query-order invariance.

`make sanitize` runs the same scenarios with AddressSanitizer and UndefinedBehaviorSanitizer. These checks exercise the tested paths; they are not a proof of correctness for every input or a benchmark of retrieval quality.

The supplied external regression fixtures were checked locally and are not included in this repository. The GitHub workflow compiles the program and runs the same commands.
