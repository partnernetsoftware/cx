// covers: C99-6.2.1
/* C99 6.2.1p4: the parameters of a function are in the scope of the block that is its body. */
static int f(enum { SAME = 1 } p) {
    enum { SAME = 2 } q = SAME;
    return (int)p + (int)q;
}
int main(void) { return f(1); }
