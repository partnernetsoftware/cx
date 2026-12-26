/* What a function may return although it looks like the address of a local object, and every index of a string literal. */
int printf(const char *, ...);
struct s { int x; int in[3]; struct s *next; };
static int data[3] = {7, 8, 9}, rows[2][3] = {{1, 2, 3}, {4, 5, 6}};
static struct s one = {10, {11, 12, 13}, 0};
static int *same(int *p) { return p ? data : 0; }
static char *second(char *s) { return &s[1]; }
static int *element(int *p, int i) { return (&p[i]); }
static int *member(struct s *p) { return &p[0].in[2]; }
static int *behind(void) { struct s local = {1, {2}, &one}; return &local.next->in[1]; }
static int *array(void) { struct s local[2] = {{1, {2}, &one}, {1, {2}, &one}}; return local[1].next->in; }
static int *row(void) { int (*p)[3] = rows; return &p[1][2]; }
static int *table(int i) { int *t[2] = {data, rows[1]}; return &t[i][1]; }
static int *fixed(void) { static int kept[3] = {20, 21, 22}; return &kept[1]; }
static int *argument(void) { int a[3] = {1}; return same(a) + 1; }
static int *difference(void) { int a[3] = {1}; return a + 2 - a + data; }
static int *compared(void) { int a[3] = {1}; return a == data ? 0 : data; }
static int *comma(void) { int a[3] = {1}; return (void)a, data; }
static int *indexed(void) { int a[3] = {1}; return &data[a[0]]; }
static _Bool truth(void) { int a[3]; return a; }
static int distance(void) { int a[3]; return &a[2] - a; }
static int cast_truth(void) { int a[3]; return (_Bool)a; }
static int part_truth(void) { int a[3]; return (_Bool)&a[0]; }
static long long numbers(void) { int a[3]; return (long long)&a[2] - (long long)a; }
static int span(void) { int a[3], *p = a; return a + 2 - p; }
static int *behind_span(void) { int a[3], *p = a; return a + 2 - p + data; }
static unsigned long long address(void) { int x = 0; return (unsigned long long)&x; }
static long long buffer(void) { char b[8]; return (long long)b; }
static int *number(void) { int a[3]; return (int *)(long long)(_Bool)a; }
static int *span_number(void) { int a[3]; return (int *)(a + 1 - a); }
static int *moved(int i) { int a[3] = {1}, *p = data; return a[0] - i + p; }
static int *moved_twice(int i) { int a[3] = {1}; return i + (&a[1] - a) + data - 1; }
static int *moved_group(int i) { int a[3] = {1}, *p = data; return a[0] * (i) + p; }
static int *moved_sign(int i) { int a[3] = {1}; return i * -(i) + (&a[2] - a) + data; }
static int *moved_member(int i, struct s *p) { return i * 2 + p->in; }
static int in_row(void) { int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; return (a)[1][2]; }
static int in_first(void) { int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; return **a; }
static int *held(struct s *q) { struct s local[2] = {{1, {2}, q}, {1, {2}, q}}; return &(*local[1].next).in[1]; }
static int *star(int *p) { return &*(p + 1); }
static int *raw(void *p) { return &((struct s *)p)->in[2]; }
int main(void) {
    char text[] = "xyz";
    int i = 3;
    printf("%c %d %d %d\n", *second(text), *element(data, 2), *member(&one), *behind());
    printf("%d %d %d %d\n", array()[2], *row(), *table(1), *fixed());
    printf("%d %d %d %d %d\n", *argument(), *difference(), *compared(), *comma(), *indexed());
    printf("%d %d\n", truth(), distance());
    printf("%d %d %d %d %d\n", *moved(0), *moved_twice(1), *moved_member(1, &one), *moved_group(2), *moved_sign(1));
    printf("%d %d %lld %d %d %d\n", cast_truth(), part_truth(), numbers(), span(), in_row(), in_first());
    printf("%d %d %d %d\n", address() != 0, buffer() != 0, (int)(long long)number(), (int)(long long)span_number());
    printf("%d %d %d %d\n", *behind_span(), *held(&one), *star(data), *raw(&one));
    printf("%d %d %d %d\n", "abc"[0], "abc"[3], "ab" "cd"[4], ""[0]);
    printf("%d %d %d %d\n", ("abc")[3], (("a\0b"))[2], (int)L"abc"[3], (int)L"a" L"b"[1]);
    printf("%d %d %d\n", "0123456789"[i], ("abc" + 1)[2], "abc"[sizeof(int) - 1]);
    return 0;
}
