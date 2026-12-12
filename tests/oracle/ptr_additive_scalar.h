#include <stddef.h>

static Element global_array[4] = {FIRST, SECOND, THIRD, FOURTH};
struct Holder { Element *cursor; };
#ifdef GLOBAL_MEMBER_CURSOR
static struct Holder internal_storage;
struct Holder external_storage;
#define internal_cursor internal_storage.cursor
#define external_cursor external_storage.cursor
#else
static Element *internal_cursor;
Element *external_cursor;
#endif

/* Check the selected element and both signs of ptrdiff_t independently. */
static int check(Element *p, Element *base, Element value, ptrdiff_t offset) {
    ptrdiff_t forward = p - base;
    ptrdiff_t backward = base - p;
    if (forward != offset || backward != -offset) return 0;
    return p[0] == value;
}

#define WALK(P, B) do { \
    P++; \
    if (!check(P, B, SECOND, 1)) return 1; \
    P--; \
    if (!check(P, B, FIRST, 0)) return 2; \
    ++P; \
    if (!check(P, B, SECOND, 1)) return 3; \
    --P; \
    if (!check(P, B, FIRST, 0)) return 4; \
    P += 2; \
    if (!check(P, B, THIRD, 2)) return 5; \
    P -= 1; \
    if (!check(P, B, SECOND, 1)) return 6; \
} while (0)

#define ADDITIVE(P, B) do { \
    Element *end = P + 3; \
    Element *next = 2 + P; \
    Element *back = end - 2; \
    if (!check(next, B, FOURTH, 3)) return 7; \
    if (!check(back, B, THIRD, 2)) return 8; \
    ptrdiff_t span = end - B; \
    ptrdiff_t reverse = B - end; \
    if (span != 4 || reverse != -4) return 9; \
} while (0)

static int parameter(Element *p, Element *base) {
    WALK(p, base);
    ADDITIVE(p, base);
    return 0;
}

static int local_and_members(Element *base) {
    Element *p = base;
    WALK(p, base);
    ADDITIVE(p, base);
    struct Holder holder;
    holder.cursor = base;
    WALK(holder.cursor, base);
    ADDITIVE(holder.cursor, base);
    return 0;
}

static int static_and_global(void) {
    Element *base = global_array;
    internal_cursor = global_array;
    WALK(internal_cursor, base);
    external_cursor = global_array;
    WALK(external_cursor, base);
    return 0;
}

static int single_object(void) {
    Element object = SECOND;
    Element *base = &object;
    Element *end = base + 1;
    Element *back = end - 1;
    ptrdiff_t span = end - base;
    ptrdiff_t reverse = base - end;
    if (span != 1 || reverse != -1) return 1;
    return !check(back, base, SECOND, 0);
}

int main(void) {
    Element array[4] = {FIRST, SECOND, THIRD, FOURTH};
    int rc = parameter(array, array);
    if (rc) return 10 + rc;
    rc = local_and_members(array);
    if (rc) return 20 + rc;
    rc = static_and_global();
    if (rc) return 30 + rc;
    return single_object() ? 40 : 0;
}
