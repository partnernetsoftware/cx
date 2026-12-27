// covers: C99-6.2.1
int f(enum { ONLY_THERE = 5 } p) { return p; }
int main(void) { return ONLY_THERE; }
