// covers: C99-6.7.5.2 C99-6.5.3.4
/* Tables of pointers to void with two dimensions, one line for each form: the size of the table and of a row,
 * the number of rows, and for a member the place of the next one and the size of the record. */
#include <stddef.h>
#include <stdio.h>

typedef void *any;
#define SHAPE(name, x) printf(name " %d %d %d\n", (int)sizeof(x), (int)sizeof((x)[0]), (int)(sizeof(x) / sizeof((x)[0])))
#define MEMBER(name, rec) (SHAPE(name, ((rec *)0)->m), \
                           printf(name " next %d %d\n", (int)offsetof(rec, z), (int)sizeof(rec)))

struct plain { void *m[2][2]; int z; };
struct deep { void **m[2][2]; int z; };
struct readonly { const void *m[2][2]; int z; };
struct named { any m[2][2]; int z; };
struct narrow { void *m[2][1]; int z; };
struct tail { char a; void *m[2][2]; char z; };
union either { void *m[2][2]; int z; };

static void statics(void) {
    static void *a[2][2];
    static any b[2][1];
    SHAPE("static plain", a);
    SHAPE("static named", b);
}
static void locals(void) {
    void *a[2][2];
    void **b[2][2];
    const void *c[2][2];
    any d[2][2];
    void *e[2][1];
    SHAPE("local plain", a);
    SHAPE("local deep", b);
    SHAPE("local readonly", c);
    SHAPE("local named", d);
    SHAPE("local narrow", e);
}

int main(void) {
    MEMBER("plain", struct plain);
    MEMBER("deep", struct deep);
    MEMBER("readonly", struct readonly);
    MEMBER("named", struct named);
    MEMBER("narrow", struct narrow);
    MEMBER("tail", struct tail);
    MEMBER("union", union either);
    fflush(stdout);
    statics();
    fflush(stdout);
    locals();
    return 0;
}
