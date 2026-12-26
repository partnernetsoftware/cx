/* The letters and the entries of environ, read and written through environ itself. A program that writes the entries of
   environ leaves POSIX, so only cx does that; the reference writes the same entries of its own list while environ is the
   list of the system, and then reads them through environ. The first printf comes after the list of the system is back.
   In posix/ because the host compiler of Windows has no environ. */
#include <stdio.h>
#include <unistd.h>
extern char **environ;
static char first[] = "FIRST=1", second[] = "SECOND=two", third[] = "THIRD=3", other[] = "SECOND=new", none[] = "FIRST=x";
static char *own[] = {first, second, third, 0};
int main(void) {
    char **saved = environ, *a, *b, *c, *d;
    char l[6];
    int k = 1, same, gone;
    environ = own;
    a = environ[0];
    b = environ[k];
    c = *(environ + 2);
    d = (&environ)[0][1];
    l[0] = environ[1][0];
    l[1] = (environ)[k][7];
    l[2] = (*environ)[4];
    l[3] = **environ;
    l[4] = *environ[2];
    l[5] = 0;
#ifdef __cx__
    environ[1][7] = 'T';
    (*environ)[6] = '9';
    environ[1] = other;
    *environ = none;
    environ[2] = 0;
#else
    environ = saved;
    second[7] = 'T';
    first[6] = '9';
    own[1] = other;
    own[0] = none;
    own[2] = 0;
    environ = own;
#endif
    same = own[1] == other && own[0] == none && environ[k] == other;
    gone = own[2] == 0 && !environ[2];
    environ = saved;
    printf("%s %s %s %s\n", a, b, c, d);
    printf("%s\n", l);
    printf("%d %d %d\n", same, gone, environ == saved);
    return 0;
}
