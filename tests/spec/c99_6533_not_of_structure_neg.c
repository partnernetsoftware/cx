// covers: C99-6.5.3.3
/* The operand of ! has scalar type (C99 6.5.3.3p1). */
struct r { int a; } r;
int main(void) { return !r; }
