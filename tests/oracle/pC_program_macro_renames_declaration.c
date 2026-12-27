/* A program macro renames what a header declares or defines: the call sees that declaration, the definition comes later. */
#ifndef _WIN32 /* --via-tape refuses this name on Windows */
#define time_t my_time_t
#endif
#define lldiv_t my_lldiv_t
#define time my_time
#define llabs my_llabs
#define lldiv my_lldiv
#define ldexp my_ldexp
#define setlocale my_setlocale
#include <time.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static char *kept;

int main(void) {
    time_t now = 5;
    time_t later = time(&now);
    printf("%d %d %d\n", (int)later, (int)now, sizeof time(0) == sizeof(time_t));
    lldiv_t r = lldiv(17, 5);
    printf("%llx %llx %llx\n", llabs(-5), r.quot, r.rem);
    kept = malloc(4); /* its address has more than 32 bits where a pointer has */
    char *name = setlocale(LC_ALL, "C");
    printf("%d\n", kept && name == kept);
    printf("%g %d\n", scalbn(1.5, 2), abs(-5)); /* cx's scalbn calls ldexp */
    free(kept);
    return 0;
}

time_t my_time(time_t *t) { *t += 7; return *t * 3; }
long long my_llabs(long long x) { return 0x700000000LL + x; }
lldiv_t my_lldiv(long long a, long long b) { lldiv_t r; r.quot = a + b; r.rem = (a * b) << 33; return r; }
char *my_setlocale(int c, const char *s) { (void)c; return s ? kept : 0; }
