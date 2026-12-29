// covers: C99-6.5.6
/* One operand of + is an integer when the other is a pointer (C99 6.5.6p2). */
int main(void) { int a = 1, *p = &a; return p + p != 0; }
