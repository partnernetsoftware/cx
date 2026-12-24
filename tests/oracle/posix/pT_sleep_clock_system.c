/* sleep, usleep, clock, system and the POSIX signal numbers. The program owns functions named like the
 * Windows calls below the library, which must not reach them. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static int bad, own;
#define CHECK(c) do { if (!(c)) { bad++; printf("line %d\n", __LINE__); } } while (0)

int Sleep(int ms) { return own += ms; }
int GetTickCount64(void) { return own += 1; }
int LoadLibraryA(int a) { return own += a; }
int GetProcAddress(int a) { return own += a; }

static long long now_ms(void) {
    struct timespec t;
    CHECK(clock_gettime(CLOCK_MONOTONIC, &t) == 0);
    return (long long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

static int status(const char *command) {
    int st = system(command);
#ifndef _WIN32
    st = st >> 8 & 255;
#endif
    return st;
}

/* Leaves nonzero bytes where the next frame's struct timespec has its padding. */
static int dirty(int n) {
    volatile unsigned char b[512];
    int sum = 0;
    for (int i = 0; i < 512; i++) b[i] = (unsigned char)(255 - (i & n));
    for (int i = 0; i < 512; i++) sum += b[i];
    return sum;
}

int main(void) {
    unsigned (*nap)(unsigned) = sleep;
    clock_t c0 = clock(), c1;
    volatile unsigned long long x = 1;
    long long t0, t1;

    CHECK(c0 != (clock_t)-1);
    t0 = now_ms();
    CHECK(dirty(0) == 512 * 255);
    CHECK(usleep(60000) == 0);
    t1 = now_ms();
    CHECK(t1 - t0 >= 40 && t1 - t0 < 5000);
    CHECK(usleep(0) == 0);
    CHECK(sleep(0) == 0);
    CHECK(dirty(0) == 512 * 255);
    t0 = now_ms();
    CHECK(nap(1) == 0);
    t1 = now_ms();
    CHECK(t1 - t0 >= 960 && t1 - t0 < 9000);

    for (int i = 0; i < 40000000; i++) x = x * 3 + 1;
    c1 = clock();
    CHECK(x != 0 && c1 > c0 && (c1 - c0) / CLOCKS_PER_SEC < 60);

    CHECK(system(0) != 0);
    CHECK(status("exit 0") == 0);
    CHECK(status("exit 7") == 7);
    CHECK(status("exit 200") == 200);

    CHECK(SIGHUP == 1 && SIGQUIT == 3 && SIGPIPE == 13 && SIGALRM == 14);
    CHECK(own == 0);
    CHECK(Sleep(1) + GetTickCount64() + LoadLibraryA(1) + GetProcAddress(1) == 10);
    printf("sleep clock system failed %d\n", bad);
    return bad != 0;
}
