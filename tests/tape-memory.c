/* Freestanding for all six targets. The twin loops never call libc. */
#ifdef HOST_REFERENCE
#include <string.h>
#endif
static unsigned char input[65792], actual[65792], expect[65792];

static unsigned char *copy_c(unsigned char *d, unsigned char *s, int n) {
    for (int i = 0; i < n; i++) d[i] = s[i];
    return d;
}
static unsigned char *fill_c(unsigned char *d, int c, int n) {
    for (int i = 0; i < n; i++) d[i] = (unsigned char)c;
    return d;
}
static int compare_c(unsigned char *a, unsigned char *b, int n) {
    for (int i = 0; i < n; i++) if (a[i] != b[i]) return (int)a[i] - (int)b[i];
    return 0;
}
static int probe(int n, int from, int to) {
    unsigned char *s = input + 64 + from;
    unsigned char *d = actual + 64 + to;
    unsigned char *r = expect + 64 + to;
    fill_c(d - 64, 165, n + 128);
    fill_c(r - 64, 165, n + 128);
    int c = -257 - to;
    if (memset(d, c, n) != d || fill_c(r, c, n) != r) return 11;
    if (compare_c(d - 64, r - 64, n + 128)) return 12;
    if (memcpy(d, s, n) != d || copy_c(r, s, n) != r) return 13;
    if (compare_c(d - 64, r - 64, n + 128)) return 14;
    if (memcmp(d, s, n) != 0) return 15;
    if (n) {
        d[n-1] ^= 255;
        if (memcmp(d, s, n) != compare_c(d, s, n)) return 16;
        d[(from * 13 + to) % n] ^= 128;
        if (memcmp(s, d, n) != compare_c(s, d, n)) return 17;
    }
    return 0;
}
static int sweep(int n) {
    /* Odd multiplier permutes all 64 destination alignments at each length. */
    for (int i = 0; i < 64; i++) {
        int rc = probe(n, i, (i * 17 + n) & 63);
        if (rc) return rc;
    }
    return 0;
}
int main(void) {
    for (int i = 0; i < 65792; i++) input[i] = (unsigned char)(i * 71 + 13);
    for (int n = 0; n <= 256; n++) {
        int rc = sweep(n);
        if (rc) return rc;
    }
    for (int p = 256; p <= 65536; p *= 2) {
        for (int k = -15; k <= 15; k++) {
            int rc = sweep(p + k);
            if (rc) return rc;
        }
    }
    for (int i = 0; i < 64; i++) for (int j = 0; j < 64; j++) {
        int rc = probe(513, i, j);
        if (rc) return rc;
    }
    return 0;
}
