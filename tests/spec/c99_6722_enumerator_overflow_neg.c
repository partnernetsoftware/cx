// covers: C99-6.7.2.2
/* C99 6.7.2.2p2, p3: the enumerator after INT_MAX would be INT_MAX + 1, which is no int. */
struct s { enum { LAST = 2147483647, PAST } m; };
int main(void) { return 0; }
