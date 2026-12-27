/* C99 6.2.3: a tag is no typedef name: S alone is not declared here. */
typedef struct S { int a; } T, *P;
S x;
int main(void) { return x.a; }
