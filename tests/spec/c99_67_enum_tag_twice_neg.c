// covers: C99-6.7.2.3
/* C99 6.7.2.3p1: the content of a tag is defined once in a scope. */
int main(void) {
    enum tag { ONE = 1 } a = ONE;
    enum tag { TWO = 2 } b = TWO;
    return (int)a + (int)b;
}
