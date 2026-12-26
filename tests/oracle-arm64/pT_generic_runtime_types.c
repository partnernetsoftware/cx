// covers: C11-6.5.1.1
// The functions of the C library have the types that the headers give them.
// The first number of a row is for the right type; the others are for a wrong result and a wrong last parameter.
#define _GNU_SOURCE
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#ifndef _WIN32
#include <sys/wait.h>
#endif

#define ROW(f, right, result, last) \
    printf("%s %d %d %d\n", #f, _Generic(f, right: 1, default: 0), _Generic(f, result: 1, default: 0), _Generic(f, last: 1, default: 0))

static void part0(void) { /* math.h */
    ROW(sin, double (*)(double), float (*)(double), double (*)(float));
    ROW(cos, double (*)(double), float (*)(double), double (*)(float));
    ROW(tan, double (*)(double), float (*)(double), double (*)(float));
    ROW(asin, double (*)(double), float (*)(double), double (*)(float));
    ROW(acos, double (*)(double), float (*)(double), double (*)(float));
    ROW(atan, double (*)(double), float (*)(double), double (*)(float));
    ROW(sinh, double (*)(double), float (*)(double), double (*)(float));
    ROW(cosh, double (*)(double), float (*)(double), double (*)(float));
    ROW(tanh, double (*)(double), float (*)(double), double (*)(float));
    ROW(asinh, double (*)(double), float (*)(double), double (*)(float));
    ROW(acosh, double (*)(double), float (*)(double), double (*)(float));
    ROW(atanh, double (*)(double), float (*)(double), double (*)(float));
    ROW(exp, double (*)(double), float (*)(double), double (*)(float));
    ROW(exp2, double (*)(double), float (*)(double), double (*)(float));
    ROW(expm1, double (*)(double), float (*)(double), double (*)(float));
    ROW(log, double (*)(double), float (*)(double), double (*)(float));
    ROW(log10, double (*)(double), float (*)(double), double (*)(float));
    ROW(log1p, double (*)(double), float (*)(double), double (*)(float));
    ROW(log2, double (*)(double), float (*)(double), double (*)(float));
    ROW(logb, double (*)(double), float (*)(double), double (*)(float));
    ROW(sqrt, double (*)(double), float (*)(double), double (*)(float));
    ROW(cbrt, double (*)(double), float (*)(double), double (*)(float));
    ROW(ceil, double (*)(double), float (*)(double), double (*)(float));
    ROW(floor, double (*)(double), float (*)(double), double (*)(float));
    ROW(fabs, double (*)(double), float (*)(double), double (*)(float));
    ROW(trunc, double (*)(double), float (*)(double), double (*)(float));
    ROW(round, double (*)(double), float (*)(double), double (*)(float));
    ROW(rint, double (*)(double), float (*)(double), double (*)(float));
    ROW(nearbyint, double (*)(double), float (*)(double), double (*)(float));
    ROW(erf, double (*)(double), float (*)(double), double (*)(float));
    ROW(erfc, double (*)(double), float (*)(double), double (*)(float));
    ROW(lgamma, double (*)(double), float (*)(double), double (*)(float));
    ROW(tgamma, double (*)(double), float (*)(double), double (*)(float));
    ROW(pow, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(fmod, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(atan2, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(hypot, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(fmax, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(fmin, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(fdim, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(copysign, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(nextafter, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(remainder, double (*)(double, double), float (*)(double, double), double (*)(double, float));
    ROW(fma, double (*)(double, double, double), float (*)(double, double, double), double (*)(double, double, float));
    ROW(ldexp, double (*)(double, int), float (*)(double, int), double (*)(double, unsigned int));
    ROW(scalbn, double (*)(double, int), float (*)(double, int), double (*)(double, unsigned int));
    ROW(scalbln, double (*)(double, long), float (*)(double, long), double (*)(double, long long));
    ROW(frexp, double (*)(double, int *), float (*)(double, int *), double (*)(double, unsigned int *));
    ROW(modf, double (*)(double, double *), float (*)(double, double *), double (*)(double, float *));
    ROW(remquo, double (*)(double, double, int *), float (*)(double, double, int *), double (*)(double, double, unsigned int *));
    ROW(nan, double (*)(const char *), float (*)(const char *), double (*)(char *));
    ROW(ilogb, int (*)(double), unsigned int (*)(double), int (*)(float));
    ROW(lrint, long (*)(double), long long (*)(double), long (*)(float));
    ROW(lround, long (*)(double), long long (*)(double), long (*)(float));
    ROW(llrint, long long (*)(double), long (*)(double), long long (*)(float));
    ROW(llround, long long (*)(double), long (*)(double), long long (*)(float));
    ROW(sinf, float (*)(float), double (*)(float), float (*)(double));
    ROW(cosf, float (*)(float), double (*)(float), float (*)(double));
    ROW(tanf, float (*)(float), double (*)(float), float (*)(double));
    ROW(asinf, float (*)(float), double (*)(float), float (*)(double));
    ROW(acosf, float (*)(float), double (*)(float), float (*)(double));
    ROW(atanf, float (*)(float), double (*)(float), float (*)(double));
    ROW(sinhf, float (*)(float), double (*)(float), float (*)(double));
    ROW(coshf, float (*)(float), double (*)(float), float (*)(double));
    ROW(tanhf, float (*)(float), double (*)(float), float (*)(double));
    ROW(asinhf, float (*)(float), double (*)(float), float (*)(double));
    ROW(acoshf, float (*)(float), double (*)(float), float (*)(double));
    ROW(atanhf, float (*)(float), double (*)(float), float (*)(double));
    ROW(expf, float (*)(float), double (*)(float), float (*)(double));
    ROW(exp2f, float (*)(float), double (*)(float), float (*)(double));
    ROW(expm1f, float (*)(float), double (*)(float), float (*)(double));
    ROW(logf, float (*)(float), double (*)(float), float (*)(double));
    ROW(log10f, float (*)(float), double (*)(float), float (*)(double));
    ROW(log1pf, float (*)(float), double (*)(float), float (*)(double));
    ROW(log2f, float (*)(float), double (*)(float), float (*)(double));
    ROW(logbf, float (*)(float), double (*)(float), float (*)(double));
    ROW(sqrtf, float (*)(float), double (*)(float), float (*)(double));
    ROW(cbrtf, float (*)(float), double (*)(float), float (*)(double));
    ROW(ceilf, float (*)(float), double (*)(float), float (*)(double));
    ROW(floorf, float (*)(float), double (*)(float), float (*)(double));
    ROW(fabsf, float (*)(float), double (*)(float), float (*)(double));
    ROW(truncf, float (*)(float), double (*)(float), float (*)(double));
    ROW(roundf, float (*)(float), double (*)(float), float (*)(double));
    ROW(rintf, float (*)(float), double (*)(float), float (*)(double));
    ROW(nearbyintf, float (*)(float), double (*)(float), float (*)(double));
    ROW(erff, float (*)(float), double (*)(float), float (*)(double));
    ROW(erfcf, float (*)(float), double (*)(float), float (*)(double));
    ROW(lgammaf, float (*)(float), double (*)(float), float (*)(double));
    ROW(tgammaf, float (*)(float), double (*)(float), float (*)(double));
    ROW(powf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(fmodf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(atan2f, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(hypotf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(fmaxf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(fminf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(fdimf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(copysignf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(nextafterf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(remainderf, float (*)(float, float), double (*)(float, float), float (*)(float, double));
    ROW(fmaf, float (*)(float, float, float), double (*)(float, float, float), float (*)(float, float, double));
    ROW(ldexpf, float (*)(float, int), double (*)(float, int), float (*)(float, unsigned int));
    ROW(scalbnf, float (*)(float, int), double (*)(float, int), float (*)(float, unsigned int));
    ROW(scalblnf, float (*)(float, long), double (*)(float, long), float (*)(float, long long));
    ROW(frexpf, float (*)(float, int *), double (*)(float, int *), float (*)(float, unsigned int *));
    ROW(modff, float (*)(float, float *), double (*)(float, float *), float (*)(float, double *));
    ROW(remquof, float (*)(float, float, int *), double (*)(float, float, int *), float (*)(float, float, unsigned int *));
    ROW(nanf, float (*)(const char *), double (*)(const char *), float (*)(char *));
    ROW(ilogbf, int (*)(float), unsigned int (*)(float), int (*)(double));
    ROW(lrintf, long (*)(float), long long (*)(float), long (*)(double));
    ROW(lroundf, long (*)(float), long long (*)(float), long (*)(double));
    ROW(llrintf, long long (*)(float), long (*)(float), long long (*)(double));
    ROW(llroundf, long long (*)(float), long (*)(float), long long (*)(double));
}

static void part1(void) { /* ctype.h */
    ROW(isalnum, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isalpha, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isblank, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(iscntrl, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isdigit, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isgraph, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(islower, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isprint, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(ispunct, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isspace, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isupper, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isxdigit, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(tolower, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(toupper, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
}

static void part2(void) { /* string.h */
    ROW(strlen, unsigned long (*)(const char *), long (*)(const char *), unsigned long (*)(char *));
    ROW(strspn, unsigned long (*)(const char *, const char *), long (*)(const char *, const char *), unsigned long (*)(const char *, char *));
    ROW(strcspn, unsigned long (*)(const char *, const char *), long (*)(const char *, const char *), unsigned long (*)(const char *, char *));
    ROW(strcmp, int (*)(const char *, const char *), unsigned int (*)(const char *, const char *), int (*)(const char *, char *));
    ROW(strcoll, int (*)(const char *, const char *), unsigned int (*)(const char *, const char *), int (*)(const char *, char *));
    ROW(strncmp, int (*)(const char *, const char *, unsigned long), unsigned int (*)(const char *, const char *, unsigned long), int (*)(const char *, const char *, long));
    ROW(strcpy, char *(*)(char *, const char *), const char *(*)(char *, const char *), char *(*)(char *, char *));
    ROW(strcat, char *(*)(char *, const char *), const char *(*)(char *, const char *), char *(*)(char *, char *));
    ROW(strtok, char *(*)(char *, const char *), const char *(*)(char *, const char *), char *(*)(char *, char *));
    ROW(stpcpy, char *(*)(char *, const char *), const char *(*)(char *, const char *), char *(*)(char *, char *));
    ROW(strncpy, char *(*)(char *, const char *, unsigned long), const char *(*)(char *, const char *, unsigned long), char *(*)(char *, const char *, long));
    ROW(strncat, char *(*)(char *, const char *, unsigned long), const char *(*)(char *, const char *, unsigned long), char *(*)(char *, const char *, long));
    ROW(stpncpy, char *(*)(char *, const char *, unsigned long), const char *(*)(char *, const char *, unsigned long), char *(*)(char *, const char *, long));
    ROW(strchr, char *(*)(const char *, int), const char *(*)(const char *, int), char *(*)(const char *, unsigned int));
    ROW(strrchr, char *(*)(const char *, int), const char *(*)(const char *, int), char *(*)(const char *, unsigned int));
    ROW(strstr, char *(*)(const char *, const char *), const char *(*)(const char *, const char *), char *(*)(const char *, char *));
    ROW(strpbrk, char *(*)(const char *, const char *), const char *(*)(const char *, const char *), char *(*)(const char *, char *));
    ROW(memcpy, void *(*)(void *, const void *, unsigned long), char *(*)(void *, const void *, unsigned long), void *(*)(void *, const void *, long));
    ROW(memmove, void *(*)(void *, const void *, unsigned long), char *(*)(void *, const void *, unsigned long), void *(*)(void *, const void *, long));
    ROW(memset, void *(*)(void *, int, unsigned long), char *(*)(void *, int, unsigned long), void *(*)(void *, int, long));
    ROW(memchr, void *(*)(const void *, int, unsigned long), char *(*)(const void *, int, unsigned long), void *(*)(const void *, int, long));
    ROW(memcmp, int (*)(const void *, const void *, unsigned long), unsigned int (*)(const void *, const void *, unsigned long), int (*)(const void *, const void *, long));
    ROW(strerror, char *(*)(int), const char *(*)(int), char *(*)(unsigned int));
    ROW(strsignal, char *(*)(int), const char *(*)(int), char *(*)(unsigned int));
    ROW(strxfrm, unsigned long (*)(char *, const char *, unsigned long), long (*)(char *, const char *, unsigned long), unsigned long (*)(char *, const char *, long));
    ROW(strdup, char *(*)(const char *), const char *(*)(const char *), char *(*)(char *));
    ROW(strndup, char *(*)(const char *, unsigned long), const char *(*)(const char *, unsigned long), char *(*)(const char *, long));
    ROW(strnlen, unsigned long (*)(const char *, unsigned long), long (*)(const char *, unsigned long), unsigned long (*)(const char *, long));
    ROW(strtok_r, char *(*)(char *, const char *, char **), const char *(*)(char *, const char *, char **), char *(*)(char *, const char *, const char **));
    ROW(strcasecmp, int (*)(const char *, const char *), unsigned int (*)(const char *, const char *), int (*)(const char *, char *));
    ROW(strncasecmp, int (*)(const char *, const char *, unsigned long), unsigned int (*)(const char *, const char *, unsigned long), int (*)(const char *, const char *, long));
}

static void part3(void) { /* stdlib.h */
    ROW(malloc, void *(*)(unsigned long), char *(*)(unsigned long), void *(*)(long));
    ROW(calloc, void *(*)(unsigned long, unsigned long), char *(*)(unsigned long, unsigned long), void *(*)(unsigned long, long));
    ROW(realloc, void *(*)(void *, unsigned long), char *(*)(void *, unsigned long), void *(*)(void *, long));
    ROW(free, void (*)(void *), int (*)(void *), void (*)(char *));
    ROW(posix_memalign, int (*)(void **, unsigned long, unsigned long), unsigned int (*)(void **, unsigned long, unsigned long), int (*)(void **, unsigned long, long));
    ROW(atoi, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(system, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(atol, long (*)(const char *), long long (*)(const char *), long (*)(char *));
    ROW(atoll, long long (*)(const char *), long (*)(const char *), long long (*)(char *));
    ROW(atof, double (*)(const char *), float (*)(const char *), double (*)(char *));
    ROW(strtol, long (*)(const char *, char **, int), long long (*)(const char *, char **, int), long (*)(const char *, char **, unsigned int));
    ROW(strtoll, long long (*)(const char *, char **, int), long (*)(const char *, char **, int), long long (*)(const char *, char **, unsigned int));
    ROW(strtoul, unsigned long (*)(const char *, char **, int), long (*)(const char *, char **, int), unsigned long (*)(const char *, char **, unsigned int));
    ROW(strtoull, unsigned long long (*)(const char *, char **, int), unsigned long (*)(const char *, char **, int), unsigned long long (*)(const char *, char **, unsigned int));
    ROW(strtod, double (*)(const char *, char **), float (*)(const char *, char **), double (*)(const char *, const char **));
    ROW(strtof, float (*)(const char *, char **), double (*)(const char *, char **), float (*)(const char *, const char **));
    ROW(abs, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(labs, long (*)(long), long long (*)(long), long (*)(long long));
    ROW(llabs, long long (*)(long long), long (*)(long long), long long (*)(long));
    ROW(rand, int (*)(void), unsigned int (*)(void), int (*)(int));
    ROW(srand, void (*)(unsigned int), int (*)(unsigned int), void (*)(int));
    ROW(exit, void (*)(int), int (*)(int), void (*)(unsigned int));
    ROW(_Exit, void (*)(int), int (*)(int), void (*)(unsigned int));
    ROW(abort, void (*)(void), int (*)(void), void (*)(int));
    ROW(atexit, int (*)(void (*)(void)), unsigned int (*)(void (*)(void)), int (*)(int (*)(void)));
    ROW(qsort, void (*)(void *, unsigned long, unsigned long, int (*)(const void *, const void *)), int (*)(void *, unsigned long, unsigned long, int (*)(const void *, const void *)), void (*)(void *, unsigned long, unsigned long, int (*)(void *, void *)));
    ROW(bsearch, void *(*)(const void *, const void *, unsigned long, unsigned long, int (*)(const void *, const void *)), char *(*)(const void *, const void *, unsigned long, unsigned long, int (*)(const void *, const void *)), void *(*)(const void *, const void *, unsigned long, unsigned long, int (*)(void *, void *)));
    ROW(getenv, char *(*)(const char *), const char *(*)(const char *), char *(*)(char *));
    ROW(setenv, int (*)(const char *, const char *, int), unsigned int (*)(const char *, const char *, int), int (*)(const char *, const char *, unsigned int));
    ROW(unsetenv, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(putenv, int (*)(char *), unsigned int (*)(char *), int (*)(const char *));
    ROW(mkstemp, int (*)(char *), unsigned int (*)(char *), int (*)(const char *));
    ROW(mkdtemp, char *(*)(char *), const char *(*)(char *), char *(*)(const char *));
    ROW(realpath, char *(*)(const char *, char *), const char *(*)(const char *, char *), char *(*)(const char *, const char *));
    ROW(mblen, int (*)(const char *, unsigned long), unsigned int (*)(const char *, unsigned long), int (*)(const char *, long));
}

static void part4(void) { /* stdio.h */
    ROW(printf, int (*)(const char *, ...), unsigned int (*)(const char *, ...), int (*)(const char *));
    ROW(scanf, int (*)(const char *, ...), unsigned int (*)(const char *, ...), int (*)(const char *));
    ROW(fprintf, int (*)(FILE *, const char *, ...), unsigned int (*)(FILE *, const char *, ...), int (*)(FILE *, const char *));
    ROW(fscanf, int (*)(FILE *, const char *, ...), unsigned int (*)(FILE *, const char *, ...), int (*)(FILE *, const char *));
    ROW(sprintf, int (*)(char *, const char *, ...), unsigned int (*)(char *, const char *, ...), int (*)(char *, const char *));
    ROW(sscanf, int (*)(const char *, const char *, ...), unsigned int (*)(const char *, const char *, ...), int (*)(const char *, const char *));
    ROW(snprintf, int (*)(char *, unsigned long, const char *, ...), unsigned int (*)(char *, unsigned long, const char *, ...), int (*)(char *, unsigned long, const char *));
    ROW(dprintf, int (*)(int, const char *, ...), unsigned int (*)(int, const char *, ...), int (*)(int, const char *));
    ROW(puts, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(remove, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(fputs, int (*)(const char *, FILE *), unsigned int (*)(const char *, FILE *), int (*)(const char *, void *));
    ROW(putchar, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(fputc, int (*)(int, FILE *), unsigned int (*)(int, FILE *), int (*)(int, void *));
    ROW(putc, int (*)(int, FILE *), unsigned int (*)(int, FILE *), int (*)(int, void *));
    ROW(ungetc, int (*)(int, FILE *), unsigned int (*)(int, FILE *), int (*)(int, void *));
    ROW(fgetc, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(getc, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(fclose, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(fflush, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(feof, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(ferror, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(fileno, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(pclose, int (*)(FILE *), unsigned int (*)(FILE *), int (*)(void *));
    ROW(getchar, int (*)(void), unsigned int (*)(void), int (*)(int));
    ROW(fgets, char *(*)(char *, int, FILE *), const char *(*)(char *, int, FILE *), char *(*)(char *, int, void *));
    ROW(fopen, FILE *(*)(const char *, const char *), void *(*)(const char *, const char *), FILE *(*)(const char *, char *));
    ROW(popen, FILE *(*)(const char *, const char *), void *(*)(const char *, const char *), FILE *(*)(const char *, char *));
    ROW(freopen, FILE *(*)(const char *, const char *, FILE *), void *(*)(const char *, const char *, FILE *), FILE *(*)(const char *, const char *, void *));
    ROW(fdopen, FILE *(*)(int, const char *), void *(*)(int, const char *), FILE *(*)(int, char *));
    ROW(tmpfile, FILE *(*)(void), void *(*)(void), FILE *(*)(int));
    ROW(fread, unsigned long (*)(void *, unsigned long, unsigned long, FILE *), long (*)(void *, unsigned long, unsigned long, FILE *), unsigned long (*)(void *, unsigned long, unsigned long, void *));
    ROW(fwrite, unsigned long (*)(const void *, unsigned long, unsigned long, FILE *), long (*)(const void *, unsigned long, unsigned long, FILE *), unsigned long (*)(const void *, unsigned long, unsigned long, void *));
    ROW(fseek, int (*)(FILE *, long, int), unsigned int (*)(FILE *, long, int), int (*)(FILE *, long, unsigned int));
    ROW(ftell, long (*)(FILE *), long long (*)(FILE *), long (*)(void *));
    ROW(rewind, void (*)(FILE *), int (*)(FILE *), void (*)(void *));
    ROW(clearerr, void (*)(FILE *), int (*)(FILE *), void (*)(void *));
    ROW(fseeko, int (*)(FILE *, off_t, int), unsigned int (*)(FILE *, off_t, int), int (*)(FILE *, off_t, unsigned int));
    ROW(ftello, off_t (*)(FILE *), int (*)(FILE *), off_t (*)(void *));
    ROW(perror, void (*)(const char *), int (*)(const char *), void (*)(char *));
    ROW(rename, int (*)(const char *, const char *), unsigned int (*)(const char *, const char *), int (*)(const char *, char *));
    ROW(tmpnam, char *(*)(char *), const char *(*)(char *), char *(*)(const char *));
    ROW(setbuf, void (*)(FILE *, char *), int (*)(FILE *, char *), void (*)(FILE *, const char *));
    ROW(setvbuf, int (*)(FILE *, char *, int, unsigned long), unsigned int (*)(FILE *, char *, int, unsigned long), int (*)(FILE *, char *, int, long));
    ROW(getline, ssize_t (*)(char **, unsigned long *, FILE *), int (*)(char **, unsigned long *, FILE *), ssize_t (*)(char **, unsigned long *, void *));
    ROW(getdelim, ssize_t (*)(char **, unsigned long *, int, FILE *), int (*)(char **, unsigned long *, int, FILE *), ssize_t (*)(char **, unsigned long *, int, void *));
}

static void part5(void) { /* time.h */
    ROW(time, time_t (*)(time_t *), int (*)(time_t *), time_t (*)(int *));
    ROW(clock, clock_t (*)(void), int (*)(void), clock_t (*)(int));
    ROW(difftime, double (*)(time_t, time_t), float (*)(time_t, time_t), double (*)(time_t, int));
    ROW(ctime, char *(*)(const time_t *), const char *(*)(const time_t *), char *(*)(time_t *));
    ROW(ctime_r, char *(*)(const time_t *, char *), const char *(*)(const time_t *, char *), char *(*)(const time_t *, const char *));
}

static void part6(void) { /* signal.h */
    ROW(raise, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(kill, int (*)(pid_t, int), unsigned int (*)(pid_t, int), int (*)(pid_t, unsigned int));
}

static void part7(void) { /* unistd.h */
    ROW(read, ssize_t (*)(int, void *, unsigned long), int (*)(int, void *, unsigned long), ssize_t (*)(int, void *, long));
    ROW(write, ssize_t (*)(int, const void *, unsigned long), int (*)(int, const void *, unsigned long), ssize_t (*)(int, const void *, long));
    ROW(pread, ssize_t (*)(int, void *, unsigned long, off_t), int (*)(int, void *, unsigned long, off_t), ssize_t (*)(int, void *, unsigned long, int));
    ROW(pwrite, ssize_t (*)(int, const void *, unsigned long, off_t), int (*)(int, const void *, unsigned long, off_t), ssize_t (*)(int, const void *, unsigned long, int));
    ROW(close, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(dup, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(isatty, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(fsync, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(fchdir, int (*)(int), unsigned int (*)(int), int (*)(unsigned int));
    ROW(dup2, int (*)(int, int), unsigned int (*)(int, int), int (*)(int, unsigned int));
    ROW(lseek, off_t (*)(int, off_t, int), int (*)(int, off_t, int), off_t (*)(int, off_t, unsigned int));
    ROW(getpid, pid_t (*)(void), unsigned int (*)(void), pid_t (*)(int));
    ROW(getppid, pid_t (*)(void), unsigned int (*)(void), pid_t (*)(int));
    ROW(fork, pid_t (*)(void), unsigned int (*)(void), pid_t (*)(int));
    ROW(setsid, pid_t (*)(void), unsigned int (*)(void), pid_t (*)(int));
    ROW(getpgrp, pid_t (*)(void), unsigned int (*)(void), pid_t (*)(int));
    ROW(getpgid, pid_t (*)(pid_t), unsigned int (*)(pid_t), pid_t (*)(unsigned int));
    ROW(setpgid, int (*)(pid_t, pid_t), unsigned int (*)(pid_t, pid_t), int (*)(pid_t, unsigned int));
    ROW(getuid, uid_t (*)(void), int (*)(void), uid_t (*)(int));
    ROW(geteuid, uid_t (*)(void), int (*)(void), uid_t (*)(int));
    ROW(getgid, gid_t (*)(void), int (*)(void), gid_t (*)(int));
    ROW(getegid, gid_t (*)(void), int (*)(void), gid_t (*)(int));
    ROW(unlink, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(rmdir, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(chdir, int (*)(const char *), unsigned int (*)(const char *), int (*)(char *));
    ROW(access, int (*)(const char *, int), unsigned int (*)(const char *, int), int (*)(const char *, unsigned int));
    ROW(link, int (*)(const char *, const char *), unsigned int (*)(const char *, const char *), int (*)(const char *, char *));
    ROW(symlink, int (*)(const char *, const char *), unsigned int (*)(const char *, const char *), int (*)(const char *, char *));
    ROW(getcwd, char *(*)(char *, unsigned long), const char *(*)(char *, unsigned long), char *(*)(char *, long));
    ROW(readlink, ssize_t (*)(const char *, char *, unsigned long), int (*)(const char *, char *, unsigned long), ssize_t (*)(const char *, char *, long));
    ROW(gethostname, int (*)(char *, unsigned long), unsigned int (*)(char *, unsigned long), int (*)(char *, long));
    ROW(pipe, int (*)(int *), unsigned int (*)(int *), int (*)(unsigned int *));
    ROW(ftruncate, int (*)(int, off_t), unsigned int (*)(int, off_t), int (*)(int, int));
    ROW(truncate, int (*)(const char *, off_t), unsigned int (*)(const char *, off_t), int (*)(const char *, int));
    ROW(sleep, unsigned int (*)(unsigned int), int (*)(unsigned int), unsigned int (*)(int));
    ROW(alarm, unsigned int (*)(unsigned int), int (*)(unsigned int), unsigned int (*)(int));
    ROW(usleep, int (*)(unsigned int), unsigned int (*)(unsigned int), int (*)(int));
    ROW(pause, int (*)(void), unsigned int (*)(void), int (*)(int));
    ROW(_exit, void (*)(int), int (*)(int), void (*)(unsigned int));
    ROW(sysconf, long (*)(int), long long (*)(int), long (*)(unsigned int));
    ROW(ttyname, char *(*)(int), const char *(*)(int), char *(*)(unsigned int));
    ROW(execv, int (*)(const char *, char *const *), unsigned int (*)(const char *, char *const *), int (*)(const char *, char **));
    ROW(execvp, int (*)(const char *, char *const *), unsigned int (*)(const char *, char *const *), int (*)(const char *, char **));
    ROW(execve, int (*)(const char *, char *const *, char *const *), unsigned int (*)(const char *, char *const *, char *const *), int (*)(const char *, char *const *, char **));
    ROW(execl, int (*)(const char *, const char *, ...), unsigned int (*)(const char *, const char *, ...), int (*)(const char *, const char *));
    ROW(execlp, int (*)(const char *, const char *, ...), unsigned int (*)(const char *, const char *, ...), int (*)(const char *, const char *));
}

static void part8(void) { /* fcntl.h */
    ROW(open, int (*)(const char *, int, ...), unsigned int (*)(const char *, int, ...), int (*)(const char *, int));
    ROW(fcntl, int (*)(int, int, ...), unsigned int (*)(int, int, ...), int (*)(int, int));
    ROW(creat, int (*)(const char *, mode_t), unsigned int (*)(const char *, mode_t), int (*)(const char *, long));
}

static void part9(void) { /* sys/stat.h */
    ROW(mkdir, int (*)(const char *, mode_t), unsigned int (*)(const char *, mode_t), int (*)(const char *, long));
    ROW(chmod, int (*)(const char *, mode_t), unsigned int (*)(const char *, mode_t), int (*)(const char *, long));
    ROW(mkfifo, int (*)(const char *, mode_t), unsigned int (*)(const char *, mode_t), int (*)(const char *, long));
    ROW(fchmod, int (*)(int, mode_t), unsigned int (*)(int, mode_t), int (*)(int, long));
    ROW(umask, mode_t (*)(mode_t), long (*)(mode_t), mode_t (*)(long));
}

#ifndef _WIN32
static void part10(void) { /* sys/wait.h */
    ROW(wait, pid_t (*)(int *), unsigned int (*)(int *), pid_t (*)(unsigned int *));
    ROW(waitpid, pid_t (*)(pid_t, int *, int), unsigned int (*)(pid_t, int *, int), pid_t (*)(pid_t, int *, unsigned int));
}
#endif

int main(void) {
    part0();
    part1();
    part2();
    part3();
    part4();
    part5();
    part6();
    part7();
    part8();
    part9();
#ifndef _WIN32
    part10();
#endif
    return 0;
}
