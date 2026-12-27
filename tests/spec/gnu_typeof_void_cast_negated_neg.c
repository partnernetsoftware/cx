/* An operand of - is a number (C99 6.5.3.3p1). */
void f(void);
int main(void) { -(__typeof__(f()))1; return 0; }
