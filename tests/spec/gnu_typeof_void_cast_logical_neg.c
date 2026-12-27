/* An operand of && is a scalar (C99 6.5.13p2). */
void f(void);
int main(void) { 1 && (__typeof__(f()))1; return 0; }
