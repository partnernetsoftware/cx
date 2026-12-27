/* The operand of the unary * has pointer type (C99 6.5.3.2p2). */
int a, *p = &a;
int main(void) { return *(int)p; }
