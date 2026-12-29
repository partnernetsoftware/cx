// covers: C99-6.5.10
/* The operands of & have integer type (C99 6.5.10p2). */
int main(void) { int a = 1, *p = &a; return 1 & p; }
