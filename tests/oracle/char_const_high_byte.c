/* Character constants with the high bit set, compared with the host compiler's plain char (C99 6.4.4.4p10). */
#include <stdio.h>
#define SHOW(x) printf(#x " %d\n", (int)(x))
#if '\351' < 0
#define PP 1
#else
#define PP 0
#endif
enum { EO = '\351', EX = '\xff' };
int go = '\351', gx = '\x80'; long gl = '\377'; unsigned gu = '\200'; char gc = '\351'; double gd = '\351';
char ga[3] = {'\200', '\xe9', '\377'}; int gi[2] = {'\351', '\x80'}; short gs = '\351'; unsigned char guc = '\351';
int cond = '\351' < 0 ? 1 : 2; struct { int a : 9; } bf = {'\351'};
static int sw(char c) { switch (c) { case '\200': return 1; case '\xe9': return 2; case '\377': return 3; case '\177': return 4; } return 9; }
static int swi(int c) { switch (c) { case '\351': return 1; } return 9; }
static int id(int x) { return x; }
int main(void) {
    char c = '\351'; int i = '\351'; long l = '\xe9'; unsigned u = '\351'; static int si = '\377'; int a[2] = {'\351', '\x80'};
    SHOW(PP); SHOW(EO); SHOW(EX); SHOW(go); SHOW(gx); SHOW(gl); SHOW(gu); SHOW(gc); SHOW(gd); SHOW(ga[0]); SHOW(ga[1]); SHOW(gi[0]); SHOW(gi[1]);
    SHOW(gs); SHOW(guc); SHOW(cond); SHOW(bf.a); SHOW(sw('\200')); SHOW(sw(c)); SHOW(sw((char)255)); SHOW(sw(127)); SHOW(swi('\351')); SHOW(swi(-23)); SHOW(swi(233)); SHOW(c); SHOW(i); SHOW(l); SHOW(u); SHOW(si);
    SHOW(a[0]); SHOW(a[1]); SHOW(c == '\351'); SHOW("\351"[0] == '\351'); SHOW('\351' + 1); SHOW(-'\351'); SHOW('\351' >> 1); SHOW('\351' * 2); SHOW('\351' < 0); SHOW(~'\377'); SHOW(!'\377'); SHOW('\200' / 2);
    SHOW(id('\351')); SHOW('\0'); SHOW('\177'); SHOW('\x7f'); SHOW(L'\351'); SHOW((unsigned char)'\351'); SHOW('\351' ? 5 : 6); SHOW((c = '\377')); SHOW(c += '\351');
    SHOW('\e'); SHOW('\E'); SHOW("\e"[0]); SHOW(L'\xe9'); SHOW(L'\377'); SHOW('a'); SHOW('\''); SHOW('\n');
    return 0;
}
