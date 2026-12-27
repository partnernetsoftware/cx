// covers: C99-6.7.2.1
/* C99 6.7.2.1p2: an array without a length needs a member before it. */
struct S { int a[]; };
int main(void) { return sizeof(struct S) != 0; }
