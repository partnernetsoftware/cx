// covers: C99-6.2.1
// covers: C99-6.7.7
/* An object or parameter in an inner scope hides a typedef name: `(T) + y` is then an addition and
   sizeof(T) is the size of the object. An inner typedef hides the object again. */
#include <stdio.h>
#include <sys/types.h>

typedef int T;
typedef char Small;
typedef struct { int a, b; } Pair;

static int locals(void) {
    int T = 6, y = 2;
    int r = (T) * y;
    r = r * 10 + ((T) + y);
    r = r * 10 + ((T) - 1);
    r = r * 10 + ((T) & y);
    (void)(T * y);
    T = T + 1;
    return r * 10 + T;
}

static int params(int Small, int y) {
    return ((Small) + y) + ((Small) - 1) + (int)sizeof(Small) * 1000;
}

static int records(void) {
    int Pair = 6, *q = &Pair;
    Pair = Pair * 2;
    return *q * 10 + (int)sizeof(Pair) + (Pair) * 3;
}

static int inner_typedef(void) {
    long T = 5;
    int r = sizeof(T);
    {
        typedef char T;
        T v = (T)300;
        r = r * 100 + v + (int)sizeof(T);
        { short T = 9; r = r * 100 + (T) + (int)sizeof(T); }
        r += (int)sizeof(T);
    }
    return r + (int)sizeof(T) + (int)((T) + 1);
}

static int standard_name(void) {
    int off_t = 3;
    return ((off_t) + 1) * 10 + (int)sizeof(off_t);
}

static int in_for(void) {
    int s = 0;
    for (short T = 1; T < 3; T++) s = s * 100 + (T) + (int)sizeof(T);
    T after = 4;
    return s * 10 + (int)sizeof after;
}

int main(void) {
    T outside = 7;
    printf("%d %d %d %d\n", locals(), params(600, 2), records(), inner_typedef());
    printf("%d %d %d\n", standard_name(), in_for(), (T)sizeof(T) + outside + (int)sizeof(Pair));
    return 0;
}
