/* A program with a stream function of its own and streams of the library.  CASE 1 to 6 give a stream of the program to a
 * function of the library, which would read its record there: --via-tape refuses them with CXM-tape-mixed-streams.
 * CASE 7 to 14 do not, or can give a stream of the library: they build and print "ok". */
#include <stdio.h>

struct mine { int fd; };
static struct mine it = {1};

#if CASE == 1
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) { FILE *f = fopen("a", "w"); return fflush(f); }
#elif CASE == 2
static FILE *g;
FILE *tmpfile(void) { return (FILE *)&it; }
static void say(const char *text) { fputs(text, g); }
int main(void) { g = tmpfile(); fputs("x\n", stdout); say("a"); return 0; }
#elif CASE == 3
FILE *fdopen(int fd, const char *mode) { it.fd = fd; return (FILE *)&it; }
int main(void) { return fclose(fdopen(1, "w")); }
#elif CASE == 4
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) { FILE *f = fopen("a", "w"), *std = stdout; fputs("x", std); return setvbuf(f, 0, _IONBF, 0); }
#elif CASE == 5
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) { FILE *f = fopen("a", "w"), *g = tmpfile(); fputs("k", g); return fflush(f); }
#elif CASE == 6
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) { FILE *f = fopen("a", "w"); return !freopen("b", "w", f); }
#elif CASE == 7
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) {
    FILE *f = stdout;
    if (it.fd == 7) f = fopen("a", "w");
    fputs("ok\n", f);
    fflush(NULL);
    fflush((FILE *)0);
    return fflush(stdout);
}
#elif CASE == 8
static FILE *fopen(const char *path, const char *mode) { return (FILE *)0; }
int main(void) { FILE *f = fopen("a", "w"); if (f) fclose(f); puts("ok"); return 0; }
#elif CASE == 9
static FILE *fopen(const char *path, const char *mode) { return stderr; }
int main(void) { FILE *f = fopen("a", "w"); fputs("", f); puts("ok"); return 0; }
#elif CASE == 10
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) {
    FILE *f = tmpfile(), *g = fopen("a", "w");
    fputs("k", f);
    rewind(f);
    printf("o%c\n", g ? fgetc(f) : '-');
    return fclose(f);
}
#elif CASE == 11
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
static int fclose(FILE *f) { return ((struct mine *)f)->fd - 1; }
int main(void) { FILE *f = fopen("a", "w"); puts("ok"); return fclose(f); }
#elif CASE == 12
struct ops { FILE *(*fopen)(const char *, const char *); int (*fflush)(FILE *); };
static FILE *make(const char *path, const char *mode) { return (FILE *)&it; }
static int done(FILE *f) { return ((struct mine *)f)->fd - 1; }
int main(void) { struct ops o = {make, done}; FILE *f = o.fopen("a", "w"); puts("ok"); return o.fflush(f); }
#elif CASE == 13
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
int main(void) { FILE *f = (fopen("a", "w"), stdout); fputs("ok\n", f); return fflush(f); }
#else
static FILE *fopen(const char *path, const char *mode) { return (FILE *)&it; }
static int show(FILE *f) { { FILE *f = fopen("a", "w"); if (!f) return 1; } fputs("ok\n", f); return fflush(f); }
int main(void) { return show(stdout); }
#endif
