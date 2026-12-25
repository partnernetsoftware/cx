// covers: C99-6.7.1
/* C99 6.7.1p2: typedef and static are both storage class specifiers. */
typedef static int T;
int main(void) { return 0; }
