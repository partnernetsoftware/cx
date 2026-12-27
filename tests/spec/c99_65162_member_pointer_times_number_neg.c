// covers: C99-6.5.16.2
/* The operands of *= have arithmetic type (C99 6.5.16.2p2). */
struct s { int *p; } s;
int main(void) { struct s *q = &s; q->p *= 2; return s.p != 0; }
