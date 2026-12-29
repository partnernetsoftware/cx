// covers: C99-6.6
/* The operand of a cast in a constant expression is a constant (C99 6.6p6, p8). */
float f = 1;
double d = (double)f;
int main(void) { return d == 1.0 ? 0 : 1; }
