// covers: C99-6.7.2.3
/* C99 6.7.2.3p1, 6.2.1p4: the parameters of a function are in the scope of the block that is its body. */
static int f(enum tag { ONE = 1 } p) {
    enum tag { TWO = 2 } q = TWO;
    return (int)p + (int)q;
}
int main(void) { return f(1); }
