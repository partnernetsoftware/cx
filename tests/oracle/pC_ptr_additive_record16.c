// covers: C99-6.5.6
#include <stddef.h>

struct Entry { int tag, a, b, tail; };
struct Holder { struct Entry *cursor; };
struct Entry *global_cursor;

static int check(struct Entry *p, struct Entry *base, int tag, ptrdiff_t offset) {
    ptrdiff_t forward = p - base;
    ptrdiff_t backward = base - p;
    if (forward != offset || backward != -offset) return 0;
    return p->tag == tag && p->tail == -tag;
}

#define WALK(P, B) do { \
    P++; \
    if (!check(P, B, 23, 1)) return 1; \
    P--; \
    if (!check(P, B, 11, 0)) return 2; \
    ++P; \
    if (!check(P, B, 23, 1)) return 3; \
    --P; \
    if (!check(P, B, 11, 0)) return 4; \
    P += 2; \
    if (!check(P, B, 37, 2)) return 5; \
    P -= 1; \
    if (!check(P, B, 23, 1)) return 6; \
} while (0)

static int parameter(struct Entry *p, struct Entry *base) {
    WALK(p, base);
    return 0;
}

static int local(struct Entry *base) {
    struct Entry *p = base;
    WALK(p, base);
    struct Entry *end = p + 3;
    struct Entry *back = end - 2;
    if (!check(back, base, 37, 2)) return 7;
    ptrdiff_t span = end - base;
    ptrdiff_t reverse = base - end;
    return span != 4 || reverse != -4 ? 8 : 0;
}

static int member(struct Entry *base) {
    struct Holder holder;
    holder.cursor = base;
    WALK(holder.cursor, base);
    return 0;
}

static int global(struct Entry *base) {
    global_cursor = base;
    WALK(global_cursor, base);
    return 0;
}

static int static_local(struct Entry *base) {
    static struct Entry *saved;
    saved = base;
    WALK(saved, base);
    return 0;
}

static int single_object(void) {
    struct Entry object = {71, 9, 10, -71};
    struct Entry *base = &object;
    struct Entry *end = base + 1;
    struct Entry *back = end - 1;
    ptrdiff_t span = end - base;
    ptrdiff_t reverse = base - end;
    if (span != 1 || reverse != -1) return 1;
    return !check(back, base, 71, 0);
}

int main(void) {
    struct Entry array[4] = {{11, 1, 2, -11}, {23, 3, 4, -23},
                             {37, 5, 6, -37}, {49, 7, 8, -49}};
    int rc = local(array);
    if (rc) return 10 + rc;
    rc = parameter(array, array);
    if (rc) return 20 + rc;
    rc = member(array);
    if (rc) return 30 + rc;
    rc = global(array);
    if (rc) return 40 + rc;
    rc = static_local(array);
    if (rc) return 50 + rc;
    return single_object() ? 60 : 0;
}
