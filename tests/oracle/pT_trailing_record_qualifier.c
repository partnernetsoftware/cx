/* A qualifier may follow the record type of a function result or an object at file scope (C99 6.7p1). */
#include <stdio.h>
struct s { int k; };
union u { int k; char b[4]; };
typedef struct s Rec;
static struct s one = {3};
static union u both = {4};
struct s const *lead(void);
struct s const *lead(void) { return &one; }
static struct s volatile *vol(void) { return &one; }
static union u const volatile *either(void) { return &both; }
Rec const *named(void) { return &one; }
static struct s const copy(void) { return one; }
struct s const *table[2];
struct s const fixed = {7};
static struct s volatile moving;
int main(void) {
    struct s const *held = &one;
    vol()->k++;
    moving.k = 8;
    table[0] = &one;
    printf("%d %d %d %d\n", lead()->k, either()->k, named()->k, copy().k);
    printf("%d %d %d %d\n", table[0]->k, held->k, fixed.k, moving.k);
    printf("%d\n", _Generic(held, struct s *: 1, const struct s *: 2));
    return 0;
}
