// covers: C99-6.5.16.2
/* The operands of *= have arithmetic type (C99 6.5.16.2p2). */
int main(void) { int a = 1, *p = &a; p *= 2; return p != 0; }
