// covers: C99-6.5.3.3
/* The operand of ~ has integer type (C99 6.5.3.3p1). */
int main(void) { double d = 5; return ~d; }
