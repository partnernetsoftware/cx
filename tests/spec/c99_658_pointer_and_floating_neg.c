// covers: C99-6.5.8
/* A pointer is not compared with a number (C99 6.5.8p2). */
int main(void) { int a = 1, *p = &a; return p < 1.5; }
