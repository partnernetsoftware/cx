// covers: C99-6.5.5
/* The operands of % have integer type (C99 6.5.5p2). */
int main(void) { double d = 5; return d % 2; }
