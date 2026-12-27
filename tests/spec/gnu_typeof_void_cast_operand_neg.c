/* An operand of + is a number or a pointer (C99 6.5.6p2). */
void f(void);
int main(void) { 1 + (__typeof__(f()))1; return 0; }
