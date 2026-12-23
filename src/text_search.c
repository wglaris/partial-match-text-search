/*
 * Partial-Match Text Search
 * Initial framework and line/report helpers: Alistair Moffat,
 * University of Melbourne, August 2026.
 * See ACKNOWLEDGEMENTS.md for the framework source.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINES 999
#define MAX_CHARS 80
#define TOP_SCORES 5
#define MAX_MATCH 10

typedef char line_t[MAX_CHARS + 1];

int read_one_line(line_t line, int max);
void print_stage(int stage);
void tadaa(void);
int read_lines(line_t lines[], int lengths[]);
int prefix_match(const char *text, const char *term);
int score_line(const char *line, int argc, char *argv[]);
int is_better_score(int first, int second, const int scores[]);
void print_line_length(line_t lines[], const int lengths[], int line_num);
void print_line_score(line_t lines[], const int scores[], int line_num);
void print_summary(line_t lines[], const int lengths[], int nlines);
void print_edge_scores(line_t lines[], const int scores[], int nlines);
void print_top_matches(line_t lines[], const int scores[], int nlines);

int
main(int argc, char *argv[]) {
    line_t lines[MAX_LINES];
    int lengths[MAX_LINES];
    int scores[MAX_LINES];
    int nlines = read_lines(lines, lengths);

    if (nlines > 0) {
        print_summary(lines, lengths, nlines);
        for (int i = 0; i < nlines; i++) {
            scores[i] = score_line(lines[i], argc, argv);
        }
        print_edge_scores(lines, scores, nlines);
        print_top_matches(lines, scores, nlines);
    }
    tadaa();
    return EXIT_SUCCESS;
}

/* Report-format helpers retained from the initial framework. */
void
print_stage(int stage) {
    printf("\n");
    printf("Stage %d\n", stage);
    printf("-------\n");
}

void
tadaa(void) {
    printf("\n");
    printf("tadaa!\n");
}

/* Framework line reader: keep at most max characters and consume the rest. */
int
read_one_line(line_t line, int max) {
    int len = 0, c;
    while ((c = getchar()) != EOF) {
        if (c == '\n') {
            line[len] = '\0';
            return len;
        }
        if (len < max) {
            line[len++] = c;
        }
    }
    if (len > 0) {
        line[len] = '\0';
        return len;
    }
    return EOF;
}

/* Store a bounded input collection together with each retained line length. */
int
read_lines(line_t lines[], int lengths[]) {
    int nlines = 0, len;
    while (nlines < MAX_LINES
            && (len = read_one_line(lines[nlines], MAX_CHARS)) != EOF) {
        lengths[nlines++] = len;
    }
    return nlines;
}

/* Count a case-insensitive common prefix at one candidate text position. */
int
prefix_match(const char *text, const char *term) {
    int length = 0;
    while (text[length] != '\0' && term[length] != '\0') {
        if (tolower((unsigned char)text[length])
                != tolower((unsigned char)term[length])) {
            break;
        }
        length++;
    }
    return length;
}

/* Reward the longest query prefix at each position; cap its length at ten. */
int
score_line(const char *line, int argc, char *argv[]) {
    int score = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        int longest = 0;
        for (int term = 1; term < argc; term++) {
            int length = prefix_match(line + i, argv[term]);
            if (length > longest) {
                longest = length;
            }
        }
        if (longest > MAX_MATCH) {
            longest = MAX_MATCH;
        }
        int power = 1;
        for (int count = 0; count < longest; count++) {
            power *= 2;
        }
        score += power - 1;
    }
    return score;
}

/* Prefer larger scores, then the earlier input line when scores are equal. */
int
is_better_score(int first, int second, const int scores[]) {
    if (second < 0 || scores[first] > scores[second]) {
        return 1;
    }
    return scores[first] == scores[second] && first < second;
}

/* Print one retained line and its length. */
void
print_line_length(line_t lines[], const int lengths[], int line_num) {
    printf("line %3d:\n", line_num);
    printf("-> %s\n", lines[line_num]);
    printf("-> length = %3d\n", lengths[line_num]);
}

/* Print one retained line and its relevance score. */
void
print_line_score(line_t lines[], const int scores[], int line_num) {
    printf("line %3d:\n", line_num);
    printf("-> %s\n", lines[line_num]);
    printf("-> score = %3d\n", scores[line_num]);
}

/* Summarise input lengths without changing the retained report format. */
void
print_summary(line_t lines[], const int lengths[], int nlines) {
    int total_length = 0;
    for (int i = 0; i < nlines; i++) {
        total_length += lengths[i];
    }
    print_stage(1);
    printf("average line = %.2f characters\n", (double)total_length / nlines);
    print_line_length(lines, lengths, 0);
    print_line_length(lines, lengths, nlines - 1);
}

/* Expose the first and last scores as a compact diagnostic summary. */
void
print_edge_scores(line_t lines[], const int scores[], int nlines) {
    print_stage(2);
    print_line_score(lines, scores, 0);
    print_line_score(lines, scores, nlines - 1);
}

/* Select up to five best candidates without printing a line twice. */
void
print_top_matches(line_t lines[], const int scores[], int nlines) {
    int selected[MAX_LINES] = {0};
    int count = nlines < TOP_SCORES ? nlines : TOP_SCORES;
    print_stage(3);
    for (int rank = 0; rank < count; rank++) {
        int best = -1;
        for (int i = 0; i < nlines; i++) {
            if (!selected[i] && is_better_score(i, best, scores)) {
                best = i;
            }
        }
        print_line_score(lines, scores, best);
        selected[best] = 1;
    }
}
