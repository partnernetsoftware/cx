/* The controlling expression of an if statement has scalar type (C99 6.8.4.1p1). */
struct r { int a; } r;
int main(void) { if (r) return 1; return 0; }
