/* Wire layout shared by the host fixture and the freestanding cx worker. */
#define WORKERS 4
#define ROUNDS 50000
#define TOTAL (WORKERS * ROUNDS)
#define LITMUS 2048
#define HANDLER WORKERS
#define GUARD 173
#ifdef _WIN32
#define SIGNALS 1
#else
#define SIGNALS 16
#endif

/* Keep the worker freestanding. Tape's raw PE frontend requests hosted
 * I/O on user typedefs; these two types have the same width under LLP64. */
#define Word unsigned int
#define Wide unsigned long long
struct Stress {
    Wide fetch;
    Word cas;
    unsigned char left, byte;
    unsigned short half;
    unsigned char right;
    Word ready, hits, sum, turns;
    Word start, arrived, turn, litmus;
    volatile Word plain;
    Word split;
    Word good[WORKERS], broken[WORKERS], stale[WORKERS], unlocked[WORKERS];
    Word failures[WORKERS], done[WORKERS];
    Word x[LITMUS], y[LITMUS], rx[LITMUS], ry[LITMUS];
    Word payload[LITMUS], published[LITMUS], received[LITMUS];
    Word fetch_ticket[TOTAL], cas_ticket[TOTAL];
    _Atomic Word issued;
    _Atomic(Wide) remaining;
    Word up_ticket[TOTAL], down_ticket[TOTAL];
    Word _Atomic set[LITMUS], toggle[LITMUS], clear[LITMUS];
    _Atomic Word sx[LITMUS], sy[LITMUS];
    Word srx[LITMUS], sry[LITMUS];
};

#ifndef STRESS_RAW_PE
/* Find the callable code in the exact file that the native loader ran. */
#define PREFIX 192
static Word fingerprint(const unsigned char *code) {
    Word h = 5381;
    for (int i = 0; i < PREFIX; i++) h = (h * 33 + code[i]) & 0x7fffffff;
    return h;
}
#endif
