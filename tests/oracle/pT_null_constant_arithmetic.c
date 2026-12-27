/* A cast to void * reads one operand: (void *)1 - 1 is GNU arithmetic on a pointer to void, no null pointer constant.
 * Nor is a conditional that begins with one. */
int printf(const char *, ...);
#define KIND(e) _Generic(e, int *: 1, long long *: 1, void *: 2, default: 3)
int main(void) {
    int one = 1, value = 7, *p = &value;
    static long long wide = 5, *q = &wide;
    void *any = p;
    printf("%d%d%d%d%d\n", KIND(one ? p : (void *)1 - 1), KIND(one ? (void *)2 - 2 : p), KIND(one ? q : (void *)(1) - 1),
           KIND(one ? p : (void *)(1 - 1)), KIND(one ? p : (void *)0 ? any : any));
    return 0;
}
