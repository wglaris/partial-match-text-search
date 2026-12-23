# Partial-Match Text Search

Exact keyword matching can miss useful candidates when search terms are incomplete or written with different capitalisation. I developed a C tool that scores partial keyword matches and returns the highest-scoring text lines, making the ranking easy to inspect.

The implementation compares query prefixes at every character position, gives longer matches more weight, and selects up to five results. Equal scores keep the original input order, so the output is repeatable. The program also handles bounded input, blank lines and a missing final newline.

## How it works

- Read short text records from standard input and search terms from command-line arguments.
- Match without case sensitivity and accept partial prefixes inside a line.
- At each position, use the strongest matching query prefix rather than counting overlapping terms twice.
- Give longer prefixes more weight, with a maximum contributing match length of ten.
- Return the five highest-scoring lines, retaining input order when scores are equal.

This is an explainable prefix-scoring heuristic. It does not compute edit distance, correct arbitrary spelling mistakes or infer semantic meaning.

## Run it

Requirements: a C11 compiler (Clang or GCC), Make, and Python 3 for the checks. The search program has no third-party runtime dependencies.

```sh
make
make demo
make test
make sanitize
```

Search your own text:

```sh
./build/text-search software data < examples/notes.txt
```

The report includes input-length information, first/last-line scores and the ranked results. See [the complete example output](examples/search-output.txt).

Without Make:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -O2 src/text_search.c -o text-search
./text-search software data < examples/notes.txt
python3 tests/test_search.py ./text-search
```

## Scoring example

For the query `search`, the line `search` scores `2^6 - 1 = 63`; `seam` scores `2^3 - 1 = 7` because its first three letters match. `SEARCH` also scores 63. Matching is attempted at every position, so `xxsearchxx` scores 63 as well.

When several query terms match at the same position, only the longest prefix contributes. Repeating a query term therefore does not increase the score. The overall score is the sum of position-level contributions.

## Scope and limits

- Designed for short ASCII text records: up to **999 lines**, each retaining at most **80 characters**.
- Excess characters in a line are discarded; later lines remain separate. Input beyond 999 lines is ignored.
- Returns up to five candidates even when all scores are zero. With no query terms, all retained lines score zero.
- Uses lexical prefixes, so a high score is a heuristic rather than a guarantee of relevance.
- File redirection or a pipe supplies input; the program does not open file paths itself.

The source is organised into input collection, scoring and result selection. See [implementation notes](docs/design.md) and [validation](docs/validation.md).

## Repository layout

```text
src/text_search.c    Input processing, prefix scoring and top-five selection
examples/            Synthetic text records and captured output
tests/               Automated black-box checks
docs/                Design and validation notes
.github/workflows/   Compilation and validation workflow
```

## Acknowledgements

The initial framework and line/report helpers were provided by **Alistair Moffat**. See [ACKNOWLEDGEMENTS.md](ACKNOWLEDGEMENTS.md) and the source header for details.
