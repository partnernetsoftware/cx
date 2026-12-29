// covers: C99-6.6
/* A bit-field has no address (C99 6.5.3.2p1, 6.6p9). */
struct { int a : 3; int b; } s;
int *p = &s.a;
int main(void) { return p != 0; }
