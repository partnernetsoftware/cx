// covers: C99-6.5.3.3
/* The operand of unary - has arithmetic type (C99 6.5.3.3p1). */
int main(void) { int a = 1, *p = &a; return -p != 0; }
