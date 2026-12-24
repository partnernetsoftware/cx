/* strspn, strcspn, strpbrk and strtok against a byte-by-byte reference: every
 * byte value, set sizes on both sides of each fast path, all alignments, empty
 * operands, duplicates, bytes after the terminator, and fixed-seed random cases. */
#include <stdio.h>
#include <string.h>

static unsigned long state = 20261223;
static unsigned rnd(unsigned n) {
    state = (state * 1103515245UL + 12345UL) & 0xffffffffUL;
    return (unsigned)(state >> 16) % n;
}
static unsigned long ref_span(const char *s, const char *set, int want) {
    unsigned long n = 0;
    for (; s[n]; n++) {
        int hit = 0;
        for (unsigned long j = 0; set[j]; j++) if (set[j] == s[n]) hit = 1;
        if (hit != want) break;
    }
    return n;
}
/* Leave nonzero bytes where the next call puts its locals. */
static int dirty(int seed) {
    volatile unsigned char junk[640];
    for (int i = 0; i < 640; i++) junk[i] = (unsigned char)(seed | 1);
    return junk[seed & 511];
}
static unsigned long sum = 0;
static int cases = 0, bad = 0;
static void check(const char *s, const char *set) {
    unsigned long a, b, rb = ref_span(s, set, 0);
    char *p, *rp = s[rb] ? (char *)s + rb : 0;
    dirty(255); a = strspn(s, set);
    dirty(255); b = strcspn(s, set);
    dirty(255); p = strpbrk(s, set);
    cases++;
    if (a != ref_span(s, set, 1) || b != rb || p != rp) {
        if (bad++ < 5)
            printf("case %d: %lu %lu %d\n", cases, a, b, p ? (int)(p - s) : -1);
    }
    sum = (sum * 31 + a * 7 + b * 3 + (p ? 1 : 0)) & 0xffffffffUL;
}

int main(void) {
    static char text[400], set[300];
    /* each byte value as text, alone and inside sets of 1 to 5 members */
    for (int c = 1; c < 256; c++) {
        for (int n = 1; n <= 5; n++) {
            for (int at = 0; at < n; at++) {
                for (int i = 0; i < n; i++) set[i] = (char)(i == at ? c : 1 + (c + 40 * (i + 1)) % 255);
                set[n] = 0;
                text[0] = (char)c; text[1] = (char)(c ^ 128); text[2] = (char)c; text[3] = 0;
                if (c == 128) text[1] = 1;
                check(text, set);
                check(text + 1, set);
            }
        }
    }
    /* all 255 bytes accepted, then all but one */
    for (int i = 0; i < 255; i++) set[i] = (char)(255 - i);
    set[255] = 0;
    for (int i = 0; i < 300; i++) text[i] = (char)(1 + i % 255);
    text[300] = 0;
    check(text, set);
    for (int i = 0; i < 255; i += 17) {
        char keep = set[i];
        set[i] = set[(i + 1) % 255];
        check(text, set);
        set[i] = keep;
    }
    check("", ""); check("", "a"); check("", "ab"); check("", "abc");
    check("abc", ""); check("aaa", "aa"); check("aab", "aaa"); check("aab", "aaaa");
    /* members and matches after either terminator must not count */
    memcpy(set, "a\0bcd", 6); memcpy(text, "aab\0abcd", 9); check(text, set);
    memcpy(set, "ab\0cd", 6); memcpy(text, "abc\0cccc", 9); check(text, set);
    memcpy(set, "abc\0d", 6); memcpy(text, "xyz\0abcd", 9); check(text, set);
    check(text, text);
    /* a second long call must not see the table of the first */
    check("abcdef", "abcdef"); check("abcdef", "uvwxyz"); check("abcdef", "abcxyz");
    for (int r = 0; r < 6000; r++) {
        int off = rnd(9), len = rnd(r % 16 ? 24 : 300), n = rnd(r % 8 ? 6 : 60), span = 1 + rnd(r % 3 ? 6 : 255);
        int base = rnd(256);
        for (int i = 0; i < n; i++) { set[i] = (char)(base + rnd(span)); if (!set[i]) set[i] = (char)200; }
        set[n] = 0;
        for (int i = 0; i < len; i++) { text[off + i] = (char)(base + rnd(span + 1)); if (!text[off + i]) text[off + i] = (char)200; }
        text[off + len] = 0;
        if (n) text[off + len + 1] = set[0];
        check(text + off, set);
    }
    static const char *const delims[] = {"", ",", ",;", ",;:", ",;: \t|"};
    for (int d = 0; d < 5; d++) {
        char buf[48] = ",,one;two: three|\xe9t\xe9,;\tend;,";
        for (char *t = strtok(buf, delims[d]); t; t = strtok(0, delims[d]))
            printf("[%d+%d]", (int)(t - buf), (int)strlen(t));
        printf("\n");
    }
    /* no delimiter after the last token: the calls after it keep returning null */
    char last[] = "one,two";
    printf("%d", strtok(last, ",") == last);
    printf("%d", strtok(0, ",") == last + 4);
    printf("%d", strtok(0, ",") == 0);
    printf("%d\n", strtok(0, ",") == 0);
    printf("cases=%d bad=%d sum=%lu\n", cases, bad, sum);
    return bad != 0;
}
