// covers: C99-6.7.2.1
/* 1024 members that point to functions, each of a type of its own: the table of types grows while a member is read, and
 * the member keeps its parameters, its result and the qualifier of what the result points to. */
#include <stdio.h>

#define EACH(m, ...) m(__VA_ARGS__, i, int) m(__VA_ARGS__, l, long) m(__VA_ARGS__, c, char) m(__VA_ARGS__, s, short) \
    m(__VA_ARGS__, d, double) m(__VA_ARGS__, f, float) m(__VA_ARGS__, u, unsigned) m(__VA_ARGS__, p, void *)
#define EACH2(m, ...) m(__VA_ARGS__, i, int) m(__VA_ARGS__, l, long) m(__VA_ARGS__, c, char) m(__VA_ARGS__, s, short) \
    m(__VA_ARGS__, d, double) m(__VA_ARGS__, f, float) m(__VA_ARGS__, u, unsigned) m(__VA_ARGS__, p, void *)
#define EACH3(m, ...) m(__VA_ARGS__, i, int) m(__VA_ARGS__, l, long) m(__VA_ARGS__, c, char) m(__VA_ARGS__, s, short) \
    m(__VA_ARGS__, d, double) m(__VA_ARGS__, f, float) m(__VA_ARGS__, u, unsigned) m(__VA_ARGS__, p, void *)

#define MEMBERS(a, A, b, B, c, C) const char *(*call_##c)(A, B, C); const long *(*back_##c)(C, B, A, int);
#define RECORDS2(a, A, b, B) struct r_##a##b { EACH3(MEMBERS, a, A, b, B) int tail; };
#define RECORDS1(unused, a, A) EACH2(RECORDS2, a, A)
EACH(RECORDS1, 0)

#define CHECK(a, A, b, B, c, C) \
    good += _Generic(&((struct r_##a##b *)0)->call_##c, const char *(**)(A, B, C): 1, default: 0); \
    good += _Generic(&((struct r_##a##b *)0)->back_##c, const long *(**)(C, B, A, int): 1, default: 0);
#define CHECKS2(a, A, b, B) EACH3(CHECK, a, A, b, B) size += (int)sizeof(struct r_##a##b);
#define CHECKS1(unused, a, A) EACH2(CHECKS2, a, A)

int main(void) {
    int good = 0, size = 0;
    EACH(CHECKS1, 0)
    printf("%d %d\n", good, size);
    return 0;
}
