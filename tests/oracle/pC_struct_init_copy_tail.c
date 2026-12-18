#include <stdio.h>
#include <string.h>

/* A local struct initialized from an lvalue must copy every byte, also when
   the size is not a multiple of 8: array element, pointer, member, plain
   variable, static, and inside a loop body; also member, array-field and
   static-local sources (legacy x64 copied slots*8 bytes with a slots*8
   stride and read static locals at a frame offset). */
struct S12 { int a, b, o; };
struct S20 { char n[16]; int o; };
struct S36 { char n[32]; int o; };
struct S68 { char n[64]; int o; };
struct S66 { char n[64]; short o; };
struct S65 { char n[64]; char o; };
struct S132 { char n[128]; int o; };
struct S7 { char n[6]; char o; };
struct W { int pad; struct S68 in; };
struct H { int pad; struct S20 in; struct S20 arr[3]; struct S20 *ptr; };


#define FAMILY(T, V)                                                     \
    {                                                                    \
        struct T arr[3], var, *ptr;                                      \
        static struct T st;                                              \
        memset(arr, 0, sizeof arr);                                      \
        arr[1].o = V;                                                    \
        var = arr[1];                                                    \
        st = arr[1];                                                     \
        ptr = &arr[1];                                                   \
        int i = 1;                                                       \
        struct T a = arr[1];                                             \
        struct T b = arr[i];                                             \
        struct T c = *ptr;                                               \
        struct T d = var;                                                \
        struct T e = st;                                                 \
        struct T f = ptr[0];                                             \
        printf("%s %d %d %d %d %d %d\n", #T, a.o, b.o, c.o, d.o, e.o, f.o); \
        for (int k = 0; k < 2; k++) {                                    \
            struct T g = arr[k];                                         \
            printf(" %d", g.o);                                          \
        }                                                                \
        printf("\n");                                                    \
    }

static void contexts(void) {
    static struct H sh;
    static struct H *sp;
    struct H h, *hp = &h;
    struct S20 pool[3];
    memset(&h, 0, sizeof h); memset(pool, 0, sizeof pool);
    h.in.o = 21; h.arr[2].o = 22; pool[1].o = 23; h.ptr = pool;
    sh = h; sp = &h;
    int i = 2, j = 1;
    struct S20 a = h.in;
    struct S20 b = hp->in;
    struct S20 c = hp->ptr[j];
    struct S20 d = sh.in;
    struct S20 e = sp->in;
    struct S20 f = sp->ptr[j];
    struct S20 g = pool[1];
    struct S20 k = hp->arr[i];
    struct S20 m = sh.arr[2];
    printf("%d %d %d %d %d %d %d %d %d\n", a.o, b.o, c.o, d.o, e.o, f.o, g.o, k.o, m.o);
    }

int main(void) {
    FAMILY(S12, 5)
    FAMILY(S20, 6)
    FAMILY(S36, 7)
    FAMILY(S68, 8)
    FAMILY(S66, 9)
    FAMILY(S65, 10)
    FAMILY(S132, 11)
    FAMILY(S7, 12)
    struct W w;
    memset(&w, 0, sizeof w);
    w.in.o = 13;
    struct S68 m = w.in;
    printf("member %d\n", m.o);
    contexts();
    return 0;
}
