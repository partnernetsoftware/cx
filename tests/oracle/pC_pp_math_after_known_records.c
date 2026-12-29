// covers: C99-6.7.2.3 C99-6.10.2 C99-7.12
/* C99 6.7.2.3p7: a tag that is only declared is an incomplete type. cx puts the full struct stat and struct dirent before a
   file that names one without its header. The functions of <math.h> that the program does not name are taken out of the
   text of the same file, and that place moves with it; the text around it has to stay as it is. */
struct stat;
struct dirent;
static int first(struct stat *s) { return s ? 1 : 10; }
static int second[3] = {4, 5, 6};
static int third(struct dirent *d) { { { return d ? 2 : 20; } } }
#include <math.h>
static int fourth(void) { return 30; }
#include <stdio.h>
static int fifth(double x) { { return x > 1.0 ? 40 : 3; } }

static double last(double x) { return rint(x) + fdim(x, 1.0); }

int main(void) {
    printf("%d %d %d %d\n", first(0), third(0), fourth(), fifth(2.0));
    printf("%d %d %d\n", second[0], second[1], second[2]);
    printf("%.17g %.17g %.17g\n", last(2.5), exp2(3.0), remainder(7.0, 4.0));
    return 0;
}
