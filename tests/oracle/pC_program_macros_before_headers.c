/* Macros of the program have the names of parameters, members and locals in headers. */
#if defined __APPLE__ && !defined __cx__ /* its headers are not under test here */
#include <ctype.h>
#include <math.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#endif
#define s 1
#define n 2
#define to 3
#define p 4
#define c (5)
#define x unknown name
#define i 6
#define r 7
#define tm_unused(a) a a
#define buf -
#define len 8
#define fmt 9
#include <ctype.h>
#include <math.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>

#ifdef _WIN32 /* no signal delivery */
#define IGNORED 1
#else
#define IGNORED (signal(SIGUSR1, SIG_IGN) == SIG_DFL)
#endif

static int near(double a, double b) { return fabs(a - b) < 1e-9; }

int main(void) {
    char text[16];
    snprintf(text, sizeof text, "%d%d", s, n);
    printf("%s %d %d\n", text, (int)strlen(text), to + p + c + i + r + len + fmt);
    printf("%d %d\n", near(sqrt(16.0), 4), near(pow(2, 10), 1024));
    char *e;
    long v = strtol("0x7fz", &e, 0);
    printf("%ld %d\n", v, *e == 'z');
    printf("%d\n", !!isdigit('3'));
    time_t zero = 0;
    printf("%d %d\n", gmtime(&zero)->tm_year, IGNORED);
    printf("%d %d\n", atoi("12"), EOF == -1);
#if s != 1 || n + to != 5
    puts("the program lost its macros");
#endif
    return 0;
}
