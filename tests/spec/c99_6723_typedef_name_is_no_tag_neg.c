/* C99 6.2.3: a typedef name is no tag: nothing declares struct T with members here. */
typedef struct { int a; } T;
struct T x;
int main(void) { return x.a; }
