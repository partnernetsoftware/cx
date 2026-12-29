// covers: C99-6.5.3
/* The operand of ++ has real or pointer type (C99 6.5.3.1p1). */
struct r { int a; } r;
int main(void) { ++r; return r.a; }
