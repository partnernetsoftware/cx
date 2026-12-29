/* A statement expression stands only in a function. */
int a;
__typeof__(({ a; })) x;
int main(void) { return 0; }
