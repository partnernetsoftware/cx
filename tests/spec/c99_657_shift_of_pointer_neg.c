// covers: C99-6.5.7
/* The operands of a shift have integer type (C99 6.5.7p2). */
int main(void) { int a = 1, *p = &a; return (p << 1) != 0; }
