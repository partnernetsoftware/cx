/* An apostrophe or a quote in a skipped group ends with its line. */
int printf(const char *, ...);

#if 0
#error the first group isn't compiled
#endif
static int a = 1;
#if 0
it's skipped
#endif
static int b = 2;
#if 0
an odd " quote and a /* comment that isn't closed on a don't line */
#endif
static int c = 3;
#ifdef NOT_DEFINED
don't \
  #else is no directive here
#warning can't
#elif 1
static int d = 4;
#else
it's not this one either
#if 1
nested, isn't it
#endif
static int d = 40;
#endif
#if 0
'"' "'" '\'' "\"" /* a comment's
#endif
in lines */
#endif
static int e = 5;
#if 0
// a line comment's apostrophe
#pragma don't
#define DON'T
#endif
static int f = 6;

int main(void) {
    int sum = 0;
#if 0
    sum = 100; /* can't */ isn't
#endif
    sum += a + b + c;
#if 0
    won't
#endif
    sum += d + e + f;
    printf("%d %d %d %d %d %d %d %d\n", a, b, c, d, e, f, sum, __LINE__);
    return 0;
}
