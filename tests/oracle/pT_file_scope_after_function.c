/* The parameters and locals of a function are out of scope after it: a name at file scope means the object there.
 * Each declaration below comes after a definition, a prototype or both, whose parameters have the same names as the
 * objects and other types. */
#include <stdio.h>

struct pair { long a, b; };
static int arr[4] = {1, 2, 3, 4}, num = 5;
static double dbl = 1.5;
static struct pair pr = {6, 7};
static const char text[] = "text";
enum { VALUE = 9 };
typedef short unit;
struct tag { char c[3]; };

static int uses(int num, char arr, char dbl, char pr, const char *text) { return num + arr + dbl + pr + text[0]; }
static int size_arr = sizeof(arr), size_num = sizeof num, size_dbl = sizeof dbl, size_pr = sizeof(pr), size_text = sizeof text;
static char buf[sizeof arr];
struct holds { char c[sizeof(pr)]; };
typedef char alias[sizeof text];
enum { IN_ENUM = sizeof(arr) };

static int proto(char num, short arr, char *dbl, int pr);
static int after_proto[] = {sizeof arr, sizeof num, sizeof dbl, sizeof(pr)};
static int *p_num = &num, *p_arr = arr, *p_elem = arr + 2;
static double *p_dbl = &dbl;
static const char *p_text = text;
static int proto(char num, short arr, char *dbl, int pr) { return num + arr + (dbl != 0) + pr; }
static struct { int *i; struct pair *p; int n; } mixed = {&num, &pr, sizeof(arr)};
static int *list[2] = {&num, arr};

static int inner(void) {
    static int num = 50;
    static char arr[2] = {60, 61};
    enum { VALUE = 70 };
    typedef long unit;
    struct tag { char c[80]; };
    { char dbl = 1, pr = 2; num += dbl + pr; }
    return num + arr[0] + VALUE + (int)sizeof(unit) + (int)sizeof(struct tag);
}
static int *q_num = &num, *q_arr = arr;
static int after_inner[] = {sizeof arr, sizeof dbl, VALUE, sizeof(unit), sizeof(struct tag)};
static int bound(int n, char (*arr)[sizeof(pr)]) { return n + (int)sizeof *arr; }
extern char later[sizeof(arr)];
char later[sizeof arr];

int main(void) {
    printf("%d %d %d %d %d\n", size_arr, size_num, size_dbl, size_pr, size_text);
    printf("%d %d %d %d\n", (int)sizeof buf, (int)sizeof(struct holds), (int)sizeof(alias), (int)IN_ENUM);
    printf("%d %d %d %d\n", after_proto[0], after_proto[1], after_proto[2], after_proto[3]);
    printf("%d %d %d %d %ld %s\n", *p_num, *p_arr, *p_elem, p_dbl == &dbl, pr.b, p_text);
    printf("%d %ld %d %d %d\n", *mixed.i, mixed.p->a, mixed.n, *list[0], list[1][1]);
    printf("%d %d %d\n", inner(), *q_num, *q_arr);
    printf("%d %d %d %d %d\n", after_inner[0], after_inner[1], after_inner[2], after_inner[3], after_inner[4]);
    printf("%d %d\n", bound(1, 0), (int)sizeof later);
    printf("%d %d\n", uses(1, 2, 3, 4, "a"), proto(1, 2, 0, 3));
    return 0;
}
