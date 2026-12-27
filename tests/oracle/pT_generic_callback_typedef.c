#include <stdio.h>
/* A pointer to function, or a pointer to such a pointer, that a typedef names through another typedef: as the type
 * of an association and as the type of the controlling expression. */
typedef int number(int);
typedef number *step;
typedef const step fixed;
typedef number *const kept;
typedef step *slot;
typedef number *const *kept_slot;
typedef int (*direct)(int);
typedef direct *place;

static int one(int x) { return x + 1; }
step g_step = one;
fixed g_fixed = one;
kept g_kept = one;
slot g_slot;
kept_slot g_kept_slot;
place g_place;
struct holder { step s; fixed f; slot at; } g_holder;

#define KIND(e) _Generic(e, step: 1, slot: 2, kept_slot: 3, place *: 4, int: 5, int *: 6, default: 9)

int main(void) {
    step here = one;
    slot to_here = &here;
    printf("%d %d %d %d\n", KIND(g_step), KIND(g_fixed), KIND(g_kept), KIND(here));
    printf("%d %d %d %d\n", KIND(&g_step), KIND(&g_fixed), KIND(&g_kept), KIND(&here));
    printf("%d %d %d %d\n", KIND(g_slot), KIND(g_kept_slot), KIND(g_place), KIND(to_here));
    printf("%d %d %d %d\n", KIND(&g_slot), KIND(&g_kept_slot), KIND(&g_place), KIND(*to_here));
    printf("%d %d %d %d\n", KIND(g_holder.s), KIND(&g_holder.f), KIND(g_holder.at), KIND(*g_holder.at));
    printf("%d %d %d\n", KIND((*to_here)(1)), KIND(one), here(1) + (*to_here)(2));
    return 0;
}
