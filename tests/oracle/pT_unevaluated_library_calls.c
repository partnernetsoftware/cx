/* The C library: the type of a call that is not evaluated is the declared result type of the function, in sizeof,
 * _Generic, a conditional, arithmetic and a pointer difference.  Nothing here is called. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <signal.h>
#include <stdarg.h>
#include <time.h>
/* No _Generic for long long: the default back ends do not separate it from long. */
#define INTEGER(e) printf("%d %d %d %d %d %d %s\n", (int)sizeof(e), (int)sizeof((e) + 1), (int)sizeof(-(e)), (int)sizeof(1 ? 0 : (e)), \
    (int)sizeof((0, (e))), _Generic((e) + 1, int: 1, unsigned: 2, long: 3, unsigned long: 4, default: 5), #e);
#define REAL(e) printf("%d %d %d %d %s\n", (int)sizeof(e), (int)sizeof((e) * 2), (int)sizeof(1 ? 1.0f : (e)), (int)sizeof((e) + 1.0), #e);
#define STRING(e) printf("%d %d %d %d %d %s\n", (int)sizeof(e), (int)sizeof(*(e)), (int)sizeof((e) - (e)), (int)sizeof((e)[0] + 1), _Generic((e) + 1, char *: 1, void *: 2, default: 3), #e);
#define POINTER(e) printf("%d %d %d %s\n", (int)sizeof(e), (int)sizeof(1 ? 0 : (e)), _Generic((e), char *: 1, void *: 2, default: 3), #e);
#define WIDE(e) printf("%d %d %d %s\n", (int)sizeof(e), (int)sizeof((e) + 1), (int)sizeof(1 ? 0 : (e)), #e);
/* The columns of INTEGER.  time_t is long long on Windows, where the default back end gives mktime the type long: 3 is either
 * of them here, and tests/tape/type_of_mktime.c asks for time_t itself. */
#define TIME(e) printf("%d %d %d %d %d %d %s\n", (int)sizeof(e), (int)sizeof((e) + 1), (int)sizeof(-(e)), (int)sizeof(1 ? 0 : (e)), \
    (int)sizeof((0, (e))), _Generic((e) + 1, int: 1, unsigned: 2, long: 3, unsigned long: 4, default: _Generic((e) + 1, time_t: 3, default: 5)), #e);
static void see(FILE *f, char *b, int n, double d, float s, va_list ap) {
    INTEGER(remove("n"))
    INTEGER(rename("a","b"))
    INTEGER(fputs("",f))
    INTEGER(puts(""))
    INTEGER(putchar(0))
    INTEGER(ungetc(0,f))
    INTEGER(printf("x"))
    INTEGER(fprintf(f,"x"))
    INTEGER(sprintf(b,"x"))
    INTEGER(snprintf(b,1,"x"))
    INTEGER(sscanf(b,"x"))
    INTEGER(vprintf("x",ap))
    INTEGER(vfprintf(f,"x",ap))
    INTEGER(vsnprintf(b,1,"x",ap))
    INTEGER(isdigit(1))
    INTEGER(isalpha(1))
    INTEGER(isspace(1))
    INTEGER(isupper(1))
    INTEGER(islower(1))
    INTEGER(isxdigit(1))
    INTEGER(isprint(1))
    INTEGER(ispunct(1))
    INTEGER(isalnum(1))
    INTEGER(toupper(1))
    INTEGER(tolower(1))
    INTEGER(strcmp(b,b))
    INTEGER(strncmp(b,b,1))
    INTEGER(memcmp(b,b,1))
    INTEGER(abs(1))
    INTEGER(atoi("1"))
    INTEGER(rand())
    INTEGER(fflush(f))
    INTEGER(fclose(f))
    INTEGER(fseek(f,0,0))
    INTEGER(ferror(f))
    INTEGER(feof(f))
    INTEGER(fgetc(f))
    INTEGER(getchar())
    INTEGER(system(""))
    INTEGER(labs(1))
    INTEGER(atol("1"))
    INTEGER(strtol("1",0,0))
    INTEGER(ftell(f))
    TIME(mktime(0))
    /* time_t and clock_t are other integer types on Windows and macOS. */
    WIDE(time(0))
    WIDE(clock() + 0L)
    INTEGER(strlen("1"))
    INTEGER(strspn(b,b))
    INTEGER(strcspn(b,b))
    INTEGER(strtoul("1",0,0))
    INTEGER(fread(b,1,1,f))
    INTEGER(fwrite(b,1,1,f))
    INTEGER(strftime(b,1,"x",0))
    REAL(atof("1"))
    REAL(strtod("1",0))
    REAL(sin(1.0))
    REAL(cos(1.0))
    REAL(tan(1.0))
    REAL(asin(1.0))
    REAL(acos(1.0))
    REAL(atan(1.0))
    REAL(atan2(1.0,1.0))
    REAL(sinh(1.0))
    REAL(cosh(1.0))
    REAL(tanh(1.0))
    REAL(exp(1.0))
    REAL(log(1.0))
    REAL(log10(1.0))
    REAL(log2(1.0))
    REAL(pow(1.0,1.0))
    REAL(sqrt(1.0))
    REAL(cbrt(1.0))
    REAL(hypot(1.0,1.0))
    REAL(fabs(1.0))
    REAL(floor(1.0))
    REAL(ceil(1.0))
    REAL(round(1.0))
    REAL(trunc(1.0))
    REAL(fmod(1.0,1.0))
    REAL(fmin(1.0,1.0))
    REAL(fmax(1.0,1.0))
    REAL(copysign(1.0,1.0))
    REAL(ldexp(1.0,1))
    REAL(frexp(1.0,&n))
    REAL(modf(1.0,&d))
    REAL(difftime(1,1))
    REAL(strtof("1",0))
    REAL(sinf(1.0f))
    REAL(cosf(1.0f))
    REAL(sqrtf(1.0f))
    REAL(fabsf(1.0f))
    REAL(floorf(1.0f))
    REAL(ceilf(1.0f))
    REAL(powf(1.0f,1.0f))
    REAL(atan2f(1.0f,1.0f))
    REAL(expf(1.0f))
    REAL(fmaxf(1.0f,1.0f))
    REAL(fminf(1.0f,1.0f))
    REAL(fmodf(1.0f,1.0f))
    REAL(hypotf(1.0f,1.0f))
    REAL(logf(1.0f))
    REAL(roundf(1.0f))
    REAL(tanf(1.0f))
    REAL(truncf(1.0f))
    REAL(modff(1.0f,&s))
    STRING(getenv(""))
    STRING(strcpy(b,b))
    STRING(strncpy(b,b,1))
    STRING(strcat(b,b))
    STRING(strncat(b,b,1))
    STRING(strstr(b,b))
    STRING(strpbrk(b,b))
    STRING(strtok(b,b))
    STRING(strerror(0))
    STRING(fgets(b,1,f))
    STRING(ctime(0))
    STRING(asctime(0))
    POINTER(malloc(1))
    POINTER(calloc(1,1))
    POINTER(realloc(0,1))
    POINTER(memcpy(b,b,1))
    POINTER(memmove(b,b,1))
    POINTER(memset(b,0,1))
    POINTER(memchr(b,0,1))
    POINTER(bsearch(b,b,1,1,0))
    WIDE(strtoll("1",0,0))
    WIDE(atoll("1"))
    WIDE(llabs(1))
    WIDE(strtoull("1",0,0))
}

static void start(int first, ...) {
    va_list ap;
    va_start(ap, first);
    see(0, 0, 0, 0, 0, ap);
    va_end(ap);
}

int main(void) {
    start(0);
    return 0;
}
