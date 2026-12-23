/* Names declared in a statement expression end with it: an outer variable of
 * the same name is visible again right after, also in its own initializer. */
#include <stdio.h>

typedef struct { int a, b; double d; } Rec;
#define MAX_INT(a, b) ({ int _a = (a); int _b = (b); _a > _b ? _a : _b; })
#define SWAP(a, b) ({ int _t = (a); (a) = (b); (b) = _t; _t; })
static int global = 50;
static int same(int v) { return v; }

int main(void) {
    int x = 3, y = 8, z = 5, i, s = 0, a[4] = { 5, 6, 7, 8 }, _t = 9;
    int q = ({ int q = 4; q + 1; });
    int deep = ({ int q = 2; ({ int q = 3; ({ int q = 4; q; }) * 10 + q; }) * 10 + q; }) * 10 + q;
    int later = ({ int t = 2; t; }), t = later + 5;
    printf("max %d %d %d\n", MAX_INT(MAX_INT(x, y), z), MAX_INT(z, MAX_INT(x, y)), MAX_INT(x, MAX_INT(MAX_INT(z, 1), y)));
    printf("own initializer %d nested %d later %d %d\n", q, deep, later, t);
    q = ({ int q = 6; q + 1; }); q += ({ int q = 1; q; });
    printf("assign %d swap %d %d %d %d\n", q, SWAP(x, y), x, y, _t);
    printf("operands %d %d\n", ({ int q = 2; q; }) * 100 + q, ({ int global = 3; global; }) + global);
    a[({ int q = 3; q; })] = q; printf("subscript %d %d\n", a[3], a[({ int q = 1; q; })]);
    printf("call %d\n", same(({ int q = 6; q; }) + q) * 10 + same(q));
    for (i = 0; i < 4; i++) { s += ({ int q = i * 2; q; }); q++; }
    printf("loop %d %d\n", s, q);
    {
        double q = 1.5;
        char c = ({ int q = 65; q; });
        double d = ({ double q = 2.5; q * 2; }) + q;
        Rec r = { 1, 2, 3 }, w = ({ Rec r = { 4, 5, 6 }; r; });
        int u = ({ int s = 0; { int q = 5; s = q; } s; });
        printf("types %d %.1f %.1f record %d %d %.0f block %d\n", c, d, q, w.a, r.b, w.d, u);
    }
    {
        enum { E = 1 };
        typedef short Type;
        int e = ({ enum { E = 7 }; E; }) * 10 + E, v = ({ int E = 6; E; }) * 10 + E;
        int size = ({ typedef char Type; (int)sizeof(Type); }) * 10 + (int)sizeof(Type);
        printf("enum %d %d type %d\n", e, v, size);
    }
    printf("done %d %d\n", q, global);
    return 0;
}
