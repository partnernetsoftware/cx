// covers: C99-6.2.7
/* All declarations of one object have a compatible type (C99 6.2.7p2). */
int main(void) { extern int x; extern unsigned x; return 0; }
int x;
