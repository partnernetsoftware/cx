/* Built for win/arm64 by tools/check-win-a64-run.cx and run by tests/win_a64_run.c: start code, arguments, calls into the C runtime and
 * kernel32 and the exit status. */
#ifdef MISSING_IMPORT
extern int Beep(unsigned frequency, unsigned milliseconds);
int main(void) { return Beep(440, 1); }
#elif defined WRITE_CODE
int main(void) { *(volatile int *)(void *)main = 0; return 0; }
#elif defined WIDE_RESULT /* the function returns 32 bits; what the upper half holds is not known: 5 with the highest bit, 7 without, 6 for 0 */
extern unsigned long long GetTickCount(void);
int main(void) { long long t = (long long)GetTickCount(); return t < 0 ? 5 : t >> 32 ? 7 : 6; }
#else
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static unsigned char zero[70001];
struct three { long a, b, c; };

static struct three turn(struct three t, double d, int n) {
    struct three r = {t.c + n, t.a, (long)(d * 2)};
    return r;
}
static long deep(int n) {
    volatile char page[5000];
    page[n] = (char)n;
    return n ? deep(n - 1) + page[n] : 0;
}

int main(int argc, char **argv) {
    char text[64] = "";
    struct three t = {1, 2, 3};
    if (argc != 3) return 1;
    for (unsigned i = 0; i < sizeof zero; i++) if (zero[i]) return 2;
    int fd = open(argv[1], O_CREAT | O_TRUNC | O_RDWR, 0600);
    if (fd < 0 || write(fd, "written and read", 16) != 16 || lseek(fd, 8, SEEK_SET) != 8 || read(fd, text, 63) != 8 || close(fd)) return 3;
    fd = open(argv[1], O_RDONLY, 0);
    if (fd < 0 || lseek(fd, 0, SEEK_END) != 16 || close(fd)) return 4;
    char *heap = malloc(100000);
    if (!heap) return 5;
    memset(heap, 7, 100000);
    t = turn(t, 2.5, 40);
    printf("%s;%s;%ld %ld %ld;%d;%ld;%.3f\n", argv[2], text, t.a, t.b, t.c, heap[99999], deep(100), 0.125);
    free(heap);
    return 43;
}
#endif
