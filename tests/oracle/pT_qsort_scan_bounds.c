/* qsort hands the compare function elements of the array only, keeps every element and changes nothing next to the
   array, for compare functions with and without a consistent order. The order itself is checked for the consistent one.
   C99 7.20.5p4 defines qsort for a consistent order only, so another library always gets that one: its lines say what
   must hold, and do not show what it does without such an order. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { GUARD = 64, MOST = 1000, WIDE = 24 };
static unsigned char room[(GUARD + MOST + GUARD) * WIDE];
static unsigned char *first, *last;
static size_t width;
static int answers;
static unsigned seed;

static int key(const void *p) { int k; memcpy(&k, p, sizeof k); return k; }

static int compare(const void *x, const void *y) {
    const unsigned char *a = x, *b = y;
    if (a < first || a >= last || b < first || b >= last || (size_t)(a - first) % width || (size_t)(b - first) % width) {
        printf("answers=%d size=%d: an address that is no element\n", answers, (int)width);
        exit(1); /* the sort may not end from here */
    }
    int p = key(a), q = key(b);
    switch (answers) {
    case 0: return (p > q) - (p < q);
    case 1: return 1;
    case 2: return -1;
    case 3: return (int)((unsigned)p * 4000037u - (unsigned)q * 4000037u); /* a difference that wraps */
    case 4: return p % 7 == 3 || q % 7 == 3 ? 0 : (p > q) - (p < q);       /* elements without an order */
    case 5: return p < q ? -1 : 1;                                         /* never equal, also to itself */
    default:
        seed = seed * 1103515245u + 12345u;
        return (int)(seed >> 16) % 3 - 1;
    }
}

static int run(int kind, int n, size_t size) {
    static unsigned char seen[MOST];
    int kept = 1, guards = 1, sorted = 1;
#ifdef __cx__
    answers = kind;
#else
    answers = 0;
#endif
    width = size; seed = 1;
    memset(room, 0x5a, sizeof room);
    first = room + GUARD * size; last = first + (size_t)n * size;
    for (int i = 0; i < n; i++) {
        int k = kind == 1 || kind == 2 ? i : (int)((unsigned)i * 7919u % (unsigned)n);
        memset(first + (size_t)i * size, k, size);
        memcpy(first + (size_t)i * size, &k, sizeof k);
    }
    qsort(first, (size_t)n, size, compare);
    memset(seen, 0, sizeof seen);
    for (int i = 0; i < n; i++) {
        const unsigned char *e = first + (size_t)i * size;
        int k = key(e);
        if (k < 0 || k >= n || seen[k]) { kept = 0; continue; }
        seen[k] = 1;
        for (size_t j = sizeof k; j < size; j++) if (e[j] != (unsigned char)k) kept = 0;
        if (i != k) sorted = 0;
    }
    for (const unsigned char *p = room; p < room + (2 * GUARD + n) * size; p++)
        if ((p < first || p >= last) && *p != 0x5a) guards = 0;
    printf("answers=%d n=%d size=%d guards=%d kept=%d%s\n", kind, n, (int)size, guards, kept,
           kind ? "" : sorted ? " sorted" : " NOT SORTED");
    return !guards || !kept || (!kind && !sorted);
}

int main(void) {
    static const int counts[] = {2, 15, 16, 17, 18, 33, 100, 1000};
    static const size_t sizes[] = {4, 8, 24};
    int bad = 0;
    for (int kind = 0; kind < 7; kind++)
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 3; j++) bad += run(kind, counts[i], sizes[j]);
    printf("bad=%d\n", bad);
    return bad != 0;
}
