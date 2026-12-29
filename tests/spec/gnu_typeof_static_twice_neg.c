/* A declaration has one storage class (C99 6.7.1p2). gcc is the reference here: it refuses the second static, clang
 * only warns of it. */
int a;
static static __typeof__(a) x;
int main(void) { return (int)x; }
