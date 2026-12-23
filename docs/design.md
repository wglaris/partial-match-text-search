# Implementation notes

## Processing flow

1. Collect up to 999 lines, keeping at most 80 ASCII characters per line.
2. Compare the beginning of every query term with the text starting at every character position.
3. Keep the longest matching prefix for that position, capped at ten characters.
4. Add `2^match_length - 1` to the line score.
5. Repeatedly select the best unselected candidate until five results have been printed or the input is exhausted.

The score comparator prefers larger scores, then smaller input-line indices. This gives deterministic tie-breaking without rearranging the stored text.

## Data structures and tradeoffs

Fixed-size arrays store text, lengths, scores and selection flags. They keep ownership simple and require no heap allocation, but impose explicit input limits. Search is a direct scan rather than an index, which suits a small bounded input collection.

Prefix scoring is transparent: a longer shared beginning contributes more than a shorter one. It can also give unrelated words a positive score, and it is not a general spelling-correction method.

## Complexity

For `N` retained lines of length at most `L`, `Q` query terms and longest query length `T`, scoring is bounded by `O(N * L * Q * min(L, T))`. Selecting `K` results costs `O(K * N)`, with `K <= 5`. Storage is `O(N * L + N)` within the fixed limits.

## Preparation of the source

The submitted implementation was recovered before preparing this repository. Cleanup separates input collection from the main function, adds comments, makes read-only parameters const and passes unsigned character values to `tolower`. The scoring rule, bounds, result order and report format are retained. The original recovered file is kept separately and is not distributed here.
