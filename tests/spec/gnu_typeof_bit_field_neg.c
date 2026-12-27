/* __typeof__ takes no bit-field. */
struct s { int m : 3; } v;
__typeof__((v.m)) x;
int main(void) { return 0; }
