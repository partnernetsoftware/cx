/* An assignment needs a value (C99 6.5.16.1p1), and a conditional with a void arm has none. */
void f(void);
int main(void) { int a = 1; a = a ? (__typeof__(f()))1 : 2; return 0; }
