/* memchr, strlen, strncmp, strcmp and the precision of %s against plain loops: every alignment and length up to three
 * words, high bytes, length 0, sizes past the object, function values, and strings that touch an unreadable page
 * on either side. */
#include <stdio.h>
#include <string.h>
#ifndef _WIN32
#include <sys/mman.h>
#endif

#define PAGE 65536ul /* a multiple of every page size of the targets */
static unsigned char *g_page; /* PAGE bytes, unreadable pages before and after */
static long g_bad, g_runs;

static void check(int ok, const char *what, int a, int b, int c) {
    g_runs++;
    if (!ok && g_bad++ < 10) printf("wrong: %s %d %d %d\n", what, a, b, c);
}

static const unsigned char *plain_chr(const unsigned char *s, int c, size_t n) {
    for (size_t i = 0; i < n; i++) if (s[i] == (unsigned char)c) return s + i;
    return 0;
}
static size_t plain_len(const unsigned char *s) { size_t n = 0; while (s[n]) n++; return n; }
static int plain_cmp(const unsigned char *a, const unsigned char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        if (!a[i]) return 0;
    }
    return 0;
}
static int sign(int v) { return (v > 0) - (v < 0); }

static const unsigned char g_bytes[] = {0x01, 0x7f, 0x80, 0x81, 0xfe, 0xff, 'a', 0x0b, 0x0a};
enum { BYTES = sizeof g_bytes, SPAN = 25 };

/* LEN bytes at P are the last or the first readable ones */
static void at(unsigned char *p, int len, void *(*chr)(const void *, int, size_t), size_t (*length)(const char *),
               int (*compare)(const char *, const char *, size_t)) {
    static char text[64];
    for (int fill = 0; fill < BYTES; fill++) {
        memset(p, g_bytes[fill], (size_t)len);
        for (int k = 0; k < BYTES; k++) {
            int c = g_bytes[k];
            check(memchr(p, c, (size_t)len) == (void *)plain_chr(p, c, (size_t)len), "memchr all", len, fill, k);
            for (int i = 0; i < len; i++) {
                unsigned char was = p[i];
                p[i] = (unsigned char)c;
                check(memchr(p, c, (size_t)len) == (void *)plain_chr(p, c, (size_t)len), "memchr", len, fill, i);
                check(memchr(p, c, (size_t)i) == (void *)plain_chr(p, c, (size_t)i), "memchr before", len, fill, i);
                check(chr(p, c | 0x5500, (size_t)len) == (void *)plain_chr(p, c, (size_t)len), "memchr value", len, fill, i);
                check(chr(p, c, (size_t)-1) == (void *)plain_chr(p, c, (size_t)len), "memchr whole", len, fill, i);
                p[i] = was;
            }
        }
        for (int i = 0; i < len; i++) {
            unsigned char was = p[i];
            p[i] = 0;
            check(strlen((char *)p) == plain_len(p) && length((char *)p) == plain_len(p), "strlen", len, fill, i);
            check(memchr(p, 0, (size_t)len) == (void *)(p + i), "memchr 0", len, fill, i);
            p[i] = was;
        }
        /* no terminator: the precision ends it */
        int n = snprintf(text, sizeof text, "%.*s", len, (char *)p);
        check(n == len && !memcmp(text, p, (size_t)len), "precision", len, fill, 0);
        if (len) check(snprintf(text, sizeof text, "%.*s", len - 1, (char *)p) == len - 1, "precision", len, fill, 1);
        memcpy(text, p, (size_t)len);
        for (int n2 = 0; n2 <= len; n2++)
            check(!strncmp((char *)p, text, (size_t)n2) && !compare(text, (char *)p, (size_t)n2), "strncmp equal", len, fill, n2);
        for (int i = 0; i < len; i++)
            for (int k = 0; k <= BYTES; k++) {
                text[i] = k == BYTES ? 0 : (char)g_bytes[k];
                int want = plain_cmp(p, (unsigned char *)text, (size_t)len);
                check(sign(strncmp((char *)p, text, (size_t)len)) == want && sign(compare(text, (char *)p, (size_t)len)) == -want,
                      "strncmp", len, i, k);
                check(!strncmp((char *)p, text, (size_t)i), "strncmp before", len, i, k);
                text[i] = (char)p[i];
            }
        if (len) {
            p[len - 1] = 0;
            text[len - 1] = 0;
            check(!strcmp((char *)p, text) && !strncmp((char *)p, text, (size_t)-1), "strcmp equal", len, fill, 0);
            text[len - 1] = (char)0x80;
            text[len] = 0;
            check(strcmp((char *)p, text) < 0 && strcmp(text, (char *)p) > 0, "strcmp", len, fill, 0);
        }
    }
}

int main(void) {
#ifdef _WIN32 /* no unreadable page here */
    static unsigned char all[3 * PAGE];
#else
    unsigned char *all = mmap(0, 3 * PAGE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (all == MAP_FAILED || mprotect(all, PAGE, PROT_NONE) || mprotect(all + 2 * PAGE, PAGE, PROT_NONE)) return 2;
#endif
    g_page = all + PAGE;
    for (int len = 0; len <= SPAN; len++) {
        at(g_page + PAGE - len, len, memchr, strlen, strncmp);
        at(g_page, len, memchr, strlen, strncmp);
        at(g_page + 1 + len % 7, len, memchr, strlen, strncmp);
        at(g_page + 8 + (len * 3) % 8, len, memchr, strlen, strncmp);
    }
    /* long ones, the byte in the last word or nowhere */
    memset(g_page, 0xff, PAGE);
    g_page[PAGE - 1] = 0;
    check(strlen((char *)g_page + 3) == PAGE - 4, "strlen long", 0, 0, 0);
    check(memchr(g_page + 5, 0, PAGE - 5) == g_page + PAGE - 1 && !memchr(g_page + 5, 0, PAGE - 6), "memchr long", 0, 0, 0);
    check(!memchr(g_page + PAGE, 1, 0) && !strncmp((char *)g_page + PAGE, "a", 0), "nothing to read", 0, 0, 0);
    printf("runs %ld wrong %ld\n", g_runs, g_bad);
    return g_bad != 0;
}
