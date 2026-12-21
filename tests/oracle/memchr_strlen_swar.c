/* Oracle test for word-at-a-time memchr and strlen:
 * empty, n=0, all 8 alignments, 0x00, ASCII, high bytes (0x80/0x81/0xfe/0xff),
 * short/long strings, and page-boundary safety (no over-read past guard page). */
#include <stdio.h>
#include <string.h>
#if defined(__linux__) || defined(__APPLE__)
#include <signal.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

static unsigned test_basic(void) {
    unsigned h = 0;
    unsigned char buf[128];
    for (int off = 0; off < 8; off++) {
        for (int len = 0; len <= 33; len++) {
            for (int i = 0; i < len; i++) buf[off + i] = (unsigned char)(1 + ((i * 7 + off) % 254));
            buf[off + len] = 0;
            size_t sl = strlen((const char *)(buf + off));
            h = h * 31u + (unsigned)sl;
            /* Search for NUL byte, first byte, middle byte, last byte, absent byte, high bytes */
            int targets[6] = { 0, 1, 0x80, 0x81, 0xfe, 0xff };
            for (int t = 0; t < 6; t++) {
                void *r = memchr(buf + off, targets[t], (size_t)(len + 1));
                long idx = r ? (long)((unsigned char *)r - (buf + off)) : -1;
                h = h * 31u + (unsigned)(idx + 2);
            }
            /* Exact n=0 must always return NULL */
            if (memchr(buf + off, buf[off], 0) != 0) return 0xdead0001u;
        }
    }
    /* High-byte carry traps: 0x01 followed by 0x80, 0x80 followed by 0x00, etc. */
    unsigned char traps[16] = { 0x01, 0x80, 0x81, 0xfe, 0xff, 0x01, 0x02, 0x7f,
                                0x80, 0x01, 0xff, 0xfe, 0x7f, 0x80, 0x00, 0x55 };
    for (int off = 0; off < 8; off++) {
        h = h * 31u + (unsigned)strlen((const char *)(traps + off));
        for (int c = 0; c < 256; c += 17) {
            void *r = memchr(traps + off, c, (size_t)(16 - off));
            long idx = r ? (long)((unsigned char *)r - (traps + off)) : -1;
            h = h * 31u + (unsigned)(idx + 2);
        }
    }
    return h;
}

static unsigned test_long(void) {
    static unsigned char big[4120];
    for (int i = 0; i < 4100; i++) big[i] = (unsigned char)('a' + (i % 26));
    big[4100] = 0;
    unsigned h = (unsigned)strlen((const char *)big);
    big[3333] = '{';
    void *p = memchr(big, '{', 4100);
    h = h * 31u + (unsigned)(p ? (long)((unsigned char *)p - big) : -1);
    void *q = memchr(big, '}', 4100);
    h = h * 31u + (unsigned)(q ? 1 : 0);
    return h;
}

static int test_page_guard(void) {
#if defined(__linux__) || defined(__APPLE__)
    /* 64 KiB is a common multiple of 4 KiB, 16 KiB (macOS/Linux arm64), and 64 KiB pages. */
    long ps = 65536;
    unsigned char *mem = (unsigned char *)mmap(0, (size_t)(ps * 2), PROT_READ | PROT_WRITE,
                                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) return 11;
    if (mprotect(mem + ps, (size_t)ps, PROT_NONE) != 0) {
        munmap(mem, (size_t)(ps * 2));
        return 12;
    }
    /* Negative control: verify guard page actually faults with SIGSEGV or SIGBUS */
    pid_t pid = fork();
    if (pid < 0) { munmap(mem, (size_t)(ps * 2)); return 13; }
    if (pid == 0) {
        volatile unsigned char v = *(volatile unsigned char *)(mem + ps);
        (void)v;
        _exit(0);
    }
    int st = 0;
    if (waitpid(pid, &st, 0) != pid || !WIFSIGNALED(st) ||
        (WTERMSIG(st) != SIGSEGV && WTERMSIG(st) != SIGBUS)) {
        munmap(mem, (size_t)(ps * 2));
        return 14;
    }
    for (int k = 1; k <= 16; k++) {
        unsigned char *s = mem + ps - k;
        for (int i = 0; i < k - 1; i++) s[i] = 'X';
        s[k - 1] = 0;
        if (strlen((const char *)s) != (size_t)(k - 1)) { munmap(mem, (size_t)(ps * 2)); return 1; }
        if (memchr(s, 'Z', (size_t)k) != 0) { munmap(mem, (size_t)(ps * 2)); return 2; }
        if (memchr(s, 0, (size_t)k) != (void *)(s + k - 1)) { munmap(mem, (size_t)(ps * 2)); return 3; }
    }
    munmap(mem, (size_t)(ps * 2));
    return 0;
#else
    return -1; /* unsupported platform, reported distinctly */
#endif
}

int main(void) {
    unsigned h1 = test_basic();
    unsigned h2 = test_long();
    int pg = test_page_guard();
    if (pg < 0) printf("h1=%u h2=%u pg=UNSUPPORTED\n", h1, h2);
    else printf("h1=%u h2=%u pg=%d\n", h1, h2, pg);
    return pg > 0 ? pg : 0;
}
