// covers: C99-6.5.3.4 C99-6.6 C99-6.7.8
#include <stdio.h>

struct Duo { char marker; char name[5]; };
static struct Duo a[7] = { [sizeof((char[3]){0})] = {'x', "a\0b"}, [sizeof "hi" + 2] = {'y', "yes"} };
int main(void) {
    printf("%d %d %d %d %d %d\n", a[2].marker == 0, a[3].marker == 'x',
           a[3].name[1] == 0, a[3].name[2] == 'b', a[4].marker == 0,
           a[5].marker == 'y');
    return 0;
}
