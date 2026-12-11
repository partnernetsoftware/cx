// covers: C99-6.5.2.3
#include <stdio.h>

struct P { int tag; unsigned short count; int extra; };
struct Q { int code; unsigned short n; double data; };
union Packet { struct P first; struct Q second; };

int main(void)
{
    union Packet packet = { .second = {17, 29, 2.0} };
    union Packet *p = &packet;
    int tag = p->first.tag;
    unsigned n = p->first.count;
    printf("%d %u %d\n", tag, n, p->second.data == 2.0);
    return 0;
}
