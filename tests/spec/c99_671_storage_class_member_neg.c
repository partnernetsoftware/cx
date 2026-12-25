// covers: C99-6.7.2.1
/* C99 6.7.2.1: a member has no storage class specifier. */
struct S { int static m; };
int main(void) { struct S s = { 0 }; return s.m; }
