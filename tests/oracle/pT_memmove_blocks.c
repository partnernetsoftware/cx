/* memmove (C99 7.21.2.2) against a byte copy through a spare buffer: every distance of -140..140, lengths around the
 * 256-byte pieces of the Tape runtime and around the distance, both directions of overlap, and the bytes on both sides
 * of the target.  Prints the cases and a sum over every buffer. */
#include <stdio.h>
#include <string.h>
enum { N = 6000, AT = 2500 };
static unsigned char buf[N], want[N], spare[N];
static unsigned long long sum;
static unsigned long long state = 88172645463325252ULL;
static int cases, failures;

static void one(long from, long to, long n) {
    for (int i = 0; i < N; i++) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        want[i] = buf[i] = (unsigned char)(state >> 56);
    }
    for (long i = 0; i < n; i++) spare[i] = buf[from + i];
    for (long i = 0; i < n; i++) want[to + i] = spare[i];
    void *r = memmove(buf + to, buf + from, (size_t)n);
    int bad = r != (void *)(buf + to);
    for (int i = 0; i < N; i++) {
        bad |= buf[i] != want[i];
        sum = sum * 31 + buf[i];
    }
    if (bad && failures++ < 8) printf("wrong: from %ld to %ld, %ld bytes\n", from, to, n);
    cases++;
}

int main(void) {
    static const long lengths[] = {0, 1, 7, 8, 9, 31, 64, 130, 255, 256, 257, 511, 512, 513, 1025};
    static const long distances[] = {191, 255, 256, 257, 300, 511, 512, 513, 1024, 1025, 2400};
    for (unsigned k = 0; k < sizeof lengths / sizeof lengths[0]; k++)
        for (long d = -140; d <= 140; d++) one(AT + (k & 7), AT + (k & 7) + d, lengths[k]);
    for (unsigned k = 0; k < sizeof distances / sizeof distances[0]; k++)
        for (long times = 0; times < 4; times++)
            for (long rest = -1; rest < 2; rest++) {
                long n = distances[k] * times + rest;
                if (n < 0 || n > 1100) continue;
                one(AT, AT + distances[k], n);
                one(AT, AT - distances[k], n);
            }
    printf("cases %d wrong %d sum %llu\n", cases, failures, sum);
    return failures != 0;
}
