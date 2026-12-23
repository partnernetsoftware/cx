#include <stdio.h>
#include <stdlib.h>

static long (*g_strtol)(const char *, char **, int) = strtol;
static double (*g_strtod)(const char *, char **) = strtod;
static float (*g_strtof)(const char *, char **) = strtof;

static long call_strtol(long (*fn)(const char *, char **, int), const char *s, char **e, int b) {
    return fn(s, e, b);
}

int main(void) {
    int cases = 0;
    char *end = 0;

    /* 1. strtol via fnptr + parameter */
    long (*p_sl)(const char *, char **, int) = strtol;
    if (call_strtol(p_sl, " -123x", &end, 10) != -123L || *end != 'x') return 1;
    cases++;

    /* 2. strtoul via fnptr */
    unsigned long (*p_sul)(const char *, char **, int) = &strtoul;
    if (p_sul("0xff!", &end, 16) != 255UL || *end != '!') return 2;
    cases++;

    /* 3. strtoll via fnptr */
    long long (*p_sll)(const char *, char **, int) = strtoll;
    if (p_sll("-9876543210#", &end, 10) != -9876543210LL || *end != '#') return 3;
    cases++;

    /* 4. strtoull via fnptr */
    unsigned long long (*p_sull)(const char *, char **, int) = strtoull;
    if (p_sull("18446744073709551615$", &end, 10) != 18446744073709551615ULL || *end != '$') return 4;
    cases++;

    /* 5. atoll via fnptr */
    long long (*p_atoll)(const char *) = atoll;
    if (p_atoll("  42949672960") != 42949672960LL) return 5;
    cases++;

    /* 6. strtod via fnptr */
    double (*p_sd)(const char *, char **) = strtod;
    if (p_sd("3.25!", &end) != 3.25 || *end != '!') return 6;
    cases++;

    /* 7. strtof via fnptr */
    float (*p_sf)(const char *, char **) = strtof;
    if (p_sf("-1.5!", &end) != -1.5f || *end != '!') return 7;
    cases++;

    /* 8. file-scope static fnptr initializers */
    if (g_strtol(" 456!", &end, 10) != 456L || *end != '!') return 8;
    if (g_strtod("2.5!", &end) != 2.5 || *end != '!') return 9;
    if (g_strtof("0.5!", &end) != 0.5f || *end != '!') return 10;
    cases++;

    printf("TAPE_STRTO_FNADDR PASS cases=%d\n", cases);
    return 0;
}
