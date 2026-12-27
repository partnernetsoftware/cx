// covers: C99-6.4.1
/* C99 6.4.1p2: a keyword is not an identifier. */
struct s { enum { int } m; };
int main(void) { return 0; }
