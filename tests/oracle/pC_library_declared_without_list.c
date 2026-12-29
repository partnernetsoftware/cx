/* A library function declared with () has the parameters of the library (C99 6.7.5.3p15, 7.1.4p2), also after its header,
   in a block and by address.  A function that the program defines itself later is its own.  Every result here is the one of
   the library and every argument has the type of its parameter, because without a list
   none is converted (6.5.2.2p6); older forms are in tools/check-own-library-names.cx. */
#include <stdio.h>
#include <string.h>
#undef strcpy /* a macro in the macOS header; C99 7.1.4 allows this */
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wdeprecated-non-prototype" /* () is what this program is about */
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif

double sqrt();
double pow();
double sin();
double atof();
double strtod();
double frexp();
double fabs();
double floor(), ceil();
void *malloc();
void *calloc();
void free();
char *getenv();
char *strcpy(); /* after the header */
char *strchr();
int atoi(), putchar();
int abs();
long atol();
void qsort();
double atan2();
double atan2(double, double);
double atan2();
int own_late();

static double (*root)() = sqrt;

static int order(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(void) {
    char text[8], *end;
    int e = 0, v[4] = {3, 1, 2, 0};
    printf("%g %g %g %g\n", sqrt(16.0), pow(2.0, 10.0), sin(0.0), atof((const char *)"2.5"));
    printf("%g %g %g %g\n", strtod((const char *)"1.5x", &end), fabs(-3.5), floor(-1.5), ceil(1.5));
    double part = frexp(8.0, &e);
    printf("%s %g %d\n", end, part, e);
    char *p = malloc((size_t)8), *q = calloc((size_t)2, (size_t)4);
    strcpy(p, "abc");
    printf("%s %d %d\n", p, q[7], (int)(strchr(p, 'c') - p));
    free((void *)p);
    free((void *)q);
    printf("%d %d %ld %d\n", atoi((const char *)"12"), abs(-4), atol((const char *)"77"), getenv((const char *)"CX_NO_SUCH_NAME") == 0);
    qsort((void *)v, (size_t)4, sizeof *v, order);
    printf("%d%d%d%d\n", v[0], v[1], v[2], v[3]);
    printf("%g\n", atan2(0, 1)); /* a list was seen: the call converts */
    {
        char *strrchr();
        double log();
        int strcmp();
        printf("%s %g %d\n", strrchr("a/b/c", '/'), log(1.0), strcmp("a", "a"));
    }
    char *(*copy)() = strcpy;
    int (*number)() = atoi;
    copy(text, (const char *)"42");
    printf("%d %g\n", number((const char *)text), root(81.0));
    printf("%d\n", own_late(5));
    return 0;
}

int own_late(int a) { return a + 1; }
