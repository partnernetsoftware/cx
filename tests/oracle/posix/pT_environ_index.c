/* environ of POSIX, indexed and moved along as the char ** that it is. The program gives environ a list of its own and does
   not write to the entries of a list. In posix/ because the host compiler of Windows has neither environ nor setenv. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern char **environ;
static char *own[] = {"FIRST=1", "SECOND=two", "THIRD=3", 0};
static int count(void) { int n = 0; while (environ[n]) n++; return n; }
static int find(const char *what) {
    for (int i = 0; environ[i]; i++) if (!strncmp(environ[i], what, strlen(what))) return i;
    return -1;
}
static int walk(void) { int n = 0; for (char **p = environ; *p; p++) n += (int)strlen(*p); return n; }
static int is(const char *name, const char *want) { const char *v = getenv(name); return v && !strcmp(v, want); }
int main(void) {
    char **e = environ;
    int same = 1, n = 0, k = 1;
    for (; e[n]; n++) same &= environ[n] == e[n] && *(environ + n) == e[n] && &environ[n] == e + n;
    printf("%d %d %d\n", same, count() == n, environ[n] == 0);
    environ = own;
    e = own;
    printf("%d %d %d %d\n", count(), environ[0] == own[0], environ[k] == own[1], *(environ + 2) == own[2]);
    printf("%d %d %d\n", find("SECOND="), find("NONE"), walk());
    printf("%d %d %d\n", (int)sizeof environ, (int)sizeof *environ, (int)sizeof **environ);
    printf("%d %d\n", _Generic(environ, char **: 1, default: 0), _Generic(environ[1], char *: 1, default: 0));
    printf("%d %d\n", (int)(&environ[3] - environ), (int)(e + 2 - environ));
    environ++;
    printf("%d %d\n", environ == e + 1, count());
    environ += 1;
    k = environ == e + 2;
    n = *environ-- == e[2];
    printf("%d %d %d\n", k, n, environ == e + 1);
    environ -= 1;
    k = is("SECOND", "two");
    n = is("THIRD", "3");
    printf("%d %d %d\n", environ == e, k, n);
    int set = setenv("FOURTH", "4", 1);
    printf("%d %d %d\n", set, count(), find("FOURTH="));
    return 0;
}
